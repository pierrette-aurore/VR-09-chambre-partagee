// tete.h - La tete et les deux yeux (positions), ecart reglable
#pragma once
#include "../piece/piece.h"

namespace interaction {

struct Vec3 { float x, y, z; };

enum class Oeil { Gauche, Droit };

struct Tete {
    Vec3  position{0.0f, 0.0f, 0.0f};   // centre de la tete, en metres
    Vec3  droite{1.0f, 0.0f, 0.0f};     // axe droit de la tete (vecteur unitaire)
    float ipd = piece::IPD;             // ecart entre les deux yeux, en metres

    // Reglage de l'ecart ; une valeur negative est refusee.
    bool regler(float nouvelEcart) {
        if (nouvelEcart < 0.0f) return false;
        ipd = nouvelEcart;
        return true;
    }

    // Position d'un oeil : decalee de la moitie de l'ecart, de part et d'autre.
    Vec3 oeil(Oeil o) const {
        const float d = (o == Oeil::Gauche ? -0.5f : 0.5f) * ipd;
        return {position.x + droite.x * d,
                position.y + droite.y * d,
                position.z + droite.z * d};
    }
};

} // namespace interaction
