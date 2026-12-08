// piece_vide.h - La piece vide aux cotes : 8 sommets, 12 triangles
// Repere : metres, origine au coin sud-ouest au sol,
//          x vers l'est (longueur), y vers le haut, z vers le nord (largeur).
// Les faces sont orientees vers l'interieur de la piece.
#pragma once
#include "piece.h"

namespace piece {

struct Sommet { float x, y, z; };

constexpr Sommet SOMMETS[8] = {
    {0.0f,    0.0f,   0.0f},    // 0 sol, sud-ouest
    {LONGUEUR, 0.0f,  0.0f},    // 1 sol, sud-est
    {LONGUEUR, 0.0f,  LARGEUR}, // 2 sol, nord-est
    {0.0f,    0.0f,   LARGEUR}, // 3 sol, nord-ouest
    {0.0f,    HAUTEUR, 0.0f},   // 4 plafond, sud-ouest
    {LONGUEUR, HAUTEUR, 0.0f},  // 5 plafond, sud-est
    {LONGUEUR, HAUTEUR, LARGEUR}, // 6 plafond, nord-est
    {0.0f,    HAUTEUR, LARGEUR} // 7 plafond, nord-ouest
};

constexpr unsigned NB_TRIANGLES = 12;

constexpr unsigned INDICES[NB_TRIANGLES * 3] = {
    0, 3, 2,  0, 2, 1,   // sol
    4, 5, 6,  4, 6, 7,   // plafond
    0, 1, 5,  0, 5, 4,   // mur sud
    3, 6, 2,  3, 7, 6,   // mur nord
    0, 7, 3,  0, 4, 7,   // mur ouest
    1, 2, 6,  1, 6, 5    // mur est
};

// Metre virtuel : une regle d'un metre posee sur le sol, le long du mur sud.
// Elle sert a verifier que la scene est a l'echelle 1.
constexpr Sommet REGLE_DEBUT = {0.0f, 0.01f, 0.10f};
constexpr Sommet REGLE_FIN   = {1.0f, 0.01f, 0.10f};
static_assert(dansTolerance(REGLE_FIN.x - REGLE_DEBUT.x, 1.0f), "la regle ne fait pas un metre");

} // namespace piece
