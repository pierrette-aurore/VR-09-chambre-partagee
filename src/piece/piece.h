// piece.h - Cotes de la chambre partagee VR-09 (en metres)
#pragma once

namespace piece {

constexpr float LONGUEUR  = 7.00f;   // murs nord et sud
constexpr float LARGEUR   = 4.00f;   // murs est et ouest
constexpr float HAUTEUR   = 2.90f;
constexpr float IPD       = 0.06f;   // ecart entre les deux yeux
constexpr float TOLERANCE = 0.02f;   // exigence du sujet : 2 cm

constexpr float absolu(float v) { return v < 0.0f ? -v : v; }

constexpr float surfaceSol()         { return LONGUEUR * LARGEUR; }
constexpr float volume()             { return LONGUEUR * LARGEUR * HAUTEUR; }
constexpr float perimetre()          { return 2.0f * (LONGUEUR + LARGEUR); }
constexpr float surfaceMurNordSud()  { return LONGUEUR * HAUTEUR; }
constexpr float surfaceMurEstOuest() { return LARGEUR * HAUTEUR; }

constexpr bool dansTolerance(float mesure, float attendu) {
    return absolu(mesure - attendu) <= TOLERANCE;
}

static_assert(dansTolerance(surfaceSol(), 28.0f), "surface du sol incorrecte");
static_assert(dansTolerance(volume(), 81.2f), "volume incorrect");

} // namespace piece
