// stats_image.h - Statistiques du temps d'image (en millisecondes)
// La duree de chaque image est fournie par l'appelant (horloge du moteur).
#pragma once

namespace interaction {

class StatsImage {
public:
    void ajouter(float ms) {
        if (ms < 0.0f) return;
        if (n_ == 0 || ms < min_) min_ = ms;
        if (n_ == 0 || ms > max_) max_ = ms;
        somme_ += ms;
        ++n_;
    }
    unsigned nombre() const { return n_; }
    float moyenneMs() const { return n_ ? somme_ / static_cast<float>(n_) : 0.0f; }
    float minMs() const { return min_; }
    float maxMs() const { return max_; }
    float images_par_seconde() const {
        const float m = moyenneMs();
        return m > 0.0f ? 1000.0f / m : 0.0f;
    }
    void remettreAZero() { n_ = 0; somme_ = 0.0f; min_ = 0.0f; max_ = 0.0f; }

private:
    unsigned n_ = 0;
    float somme_ = 0.0f, min_ = 0.0f, max_ = 0.0f;
};

} // namespace interaction
