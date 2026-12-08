// Verifications du jalon 1 (hors moteur) : cotes, piece vide, tete, temps d'image
#include <cstdio>
#include "../src/piece/piece_vide.h"
#include "../src/interaction/tete.h"
#include "../src/interaction/stats_image.h"

static int echecs = 0;
#define VERIFIER(c) do { if (!(c)) { std::printf("ECHEC ligne %d : %s\n", __LINE__, #c); ++echecs; } } while (0)

int main() {
    using namespace piece;
    VERIFIER(dansTolerance(surfaceSol(), 28.0f));
    VERIFIER(dansTolerance(perimetre(), 22.0f));
    VERIFIER(dansTolerance(surfaceMurNordSud(), 20.3f));
    VERIFIER(dansTolerance(surfaceMurEstOuest(), 11.6f));

    // chaque triangle doit etre tourne vers l'interieur de la piece
    const Sommet c = {LONGUEUR / 2, HAUTEUR / 2, LARGEUR / 2};
    for (unsigned t = 0; t < NB_TRIANGLES; ++t) {
        const Sommet &a = SOMMETS[INDICES[3*t]], &b = SOMMETS[INDICES[3*t+1]], &d = SOMMETS[INDICES[3*t+2]];
        const float ux = b.x-a.x, uy = b.y-a.y, uz = b.z-a.z;
        const float vx = d.x-a.x, vy = d.y-a.y, vz = d.z-a.z;
        const float nx = uy*vz-uz*vy, ny = uz*vx-ux*vz, nz = ux*vy-uy*vx;
        const float gx = (a.x+b.x+d.x)/3, gy = (a.y+b.y+d.y)/3, gz = (a.z+b.z+d.z)/3;
        VERIFIER(nx*(c.x-gx) + ny*(c.y-gy) + nz*(c.z-gz) > 0.0f);
    }

    interaction::Tete tete;
    tete.position = {1.0f, 1.5f, 2.0f};
    const auto g = tete.oeil(interaction::Oeil::Gauche);
    const auto dr = tete.oeil(interaction::Oeil::Droit);
    VERIFIER(dansTolerance(dr.x - g.x, piece::IPD));
    VERIFIER(tete.regler(0.065f) && dansTolerance(tete.oeil(interaction::Oeil::Droit).x - tete.oeil(interaction::Oeil::Gauche).x, 0.065f));
    VERIFIER(!tete.regler(-1.0f));

    interaction::StatsImage s;
    s.ajouter(10.0f); s.ajouter(20.0f);
    VERIFIER(s.nombre() == 2 && s.moyenneMs() == 15.0f && s.minMs() == 10.0f && s.maxMs() == 20.0f);

    std::printf(echecs ? "%d echec(s)\n" : "tout est bon\n", echecs);
    return echecs ? 1 : 0;
}
