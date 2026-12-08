// main.cpp - S1 : la tete, les deux yeux et le temps d'image, dans le simulateur NKXR
// (sans fenetre : pose scriptee, aucune souris ni casque requis).
#include <cmath>
#include <cstdio>

#include "NKXR/NKXR.h"
#include "NKTime/NkChrono.h"

#include "piece_vide.h"
#include "../interaction/stats_image.h"

using namespace nkentseu;
using namespace nkentseu::xr;

int main() {
    // --- Session simulee : tete au centre de la piece, ecart des yeux regle ---
    NkXrSessionDesc desc;
    desc.backend = NkXrBackendType::NK_XR_BACKEND_SIMULATOR;
    desc.window = nullptr;                 // mode sans tete
    desc.ipdMeters = piece::IPD;           // ecart entre les deux yeux
    desc.simulator.poseFixed = true;
    desc.simulator.yawDegrees = 0.0f;
    desc.simulator.pitchDegrees = 0.0f;
    desc.simulator.position = NkVec3f(piece::LONGUEUR * 0.5f, desc.simulator.eyeHeightMeters, piece::LARGEUR * 0.5f);

    NkXrSession* session = NkXrSession::Create(desc);
    if (session == nullptr) {
        std::printf("ERREUR : session NKXR non creee\n");
        return 1;
    }

    // --- Attendre que le systeme accepte Begin() ---
    NkXrEvent evenement;
    for (int i = 0; i < 100 && session->GetState() != NkXrSessionState::NK_XR_STATE_READY; ++i) {
        while (session->PollEvent(evenement)) {}
    }
    if (!session->Begin()) {
        std::printf("ERREUR : Begin() refuse (etat %d)\n", static_cast<int>(session->GetState()));
        NkXrSession::Destroy(session);
        return 1;
    }

    const NkXrSpace espace(NkXrSpaceType::NK_XR_SPACE_STAGE);
    const int imagesIgnorees = 30;    // chauffe
    const int imagesMesurees = 600;
    interaction::StatsImage intervalle;   // temps entre deux images
    interaction::StatsImage calcul;       // temps de calcul d'une image

    float64 debutPrecedent = -1.0;
    NkXrView vues[NK_XR_EYE_COUNT];
    bool vuesLues = false;

    for (int i = 0; i < imagesIgnorees + imagesMesurees; ++i) {
        while (session->PollEvent(evenement)) {}

        NkXrFrameState etat;
        if (!session->WaitFrame(etat)) break;
        const float64 debut = NkChrono::Now().milliseconds;
        session->BeginFrame();

        if (session->LocateViews(espace, etat.predictedDisplayTime, vues)) vuesLues = true;

        NkXrFrameEndInfo fin;
        fin.displayTime = etat.predictedDisplayTime;
        session->EndFrame(fin);
        const float64 apres = NkChrono::Now().milliseconds;

        if (i >= imagesIgnorees) {
            calcul.ajouter(static_cast<float>(apres - debut));
            if (debutPrecedent >= 0.0) intervalle.ajouter(static_cast<float>(debut - debutPrecedent));
        }
        debutPrecedent = debut;
    }

    // --- Les deux yeux : positions, ecart, projection de chaque oeil ---
    if (vuesLues) {
        const float dx = vues[1].position.x - vues[0].position.x;
        const float dy = vues[1].position.y - vues[0].position.y;
        const float dz = vues[1].position.z - vues[0].position.z;
        const float ecart = std::sqrt(dx * dx + dy * dy + dz * dz);
        std::printf("IPD regle : %.4f m, ecart mesure entre les yeux : %.4f m\n", piece::IPD, ecart);
        for (uint32 e = 0; e < NK_XR_EYE_COUNT; ++e) {
            const NkXrFov& f = vues[e].fov;
            std::printf("oeil %u : position (%.3f, %.3f, %.3f) fov g=%.3f d=%.3f h=%.3f b=%.3f rad\n", e,
                        vues[e].position.x, vues[e].position.y, vues[e].position.z,
                        f.angleLeft, f.angleRight, f.angleUp, f.angleDown);
            const NkMat4f projection = NkXrProjectionFromFov(f, 0.05f, 50.0f, false);
            std::printf("oeil %u : projection [0][0]=%.4f [1][1]=%.4f [2][0]=%.4f [2][1]=%.4f\n", e,
                        projection.mat[0][0], projection.mat[1][1], projection.mat[2][0], projection.mat[2][1]);
        }
    } else {
        std::printf("ERREUR : LocateViews n'a rien rendu\n");
    }

    // --- Temps d'image (a recopier dans MESURES.md avec la machine et la date) ---
    std::printf("TEMPS D'IMAGE (%u images, apres %d de chauffe)\n", intervalle.nombre(), imagesIgnorees);
    std::printf("  intervalle entre images : moyenne %.3f ms, min %.3f ms, max %.3f ms (%.1f images/s)\n",
                intervalle.moyenneMs(), intervalle.minMs(), intervalle.maxMs(), intervalle.images_par_seconde());
    std::printf("  calcul d'une image      : moyenne %.4f ms, min %.4f ms, max %.4f ms\n",
                calcul.moyenneMs(), calcul.minMs(), calcul.maxMs());

    session->End();
    NkXrSession::Destroy(session);
    return 0;
}
