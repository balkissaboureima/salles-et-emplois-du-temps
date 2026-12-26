#include "Creneau.hpp"

#include <ostream>
#include <stdexcept>

Creneau::Creneau(Jour jour, int debut, int fin)
    : jour_(jour), debut_(debut), fin_(fin) {
    if (debut_ < 0 || fin_ > 24 * 60 || debut_ >= fin_) {
        throw std::invalid_argument("Creneau invalide");
    }
}
Jour Creneau::jour() const { return jour_; }
int Creneau::debut() const { return debut_; }
int Creneau::fin() const { return fin_; }

bool Creneau::chevauche(const Creneau& autre) const {
    return jour_ == autre.jour_
        && debut_ < autre.fin_
        && autre.debut_ < fin_;
}

bool Creneau::operator==(const Creneau& autre) const {
    return jour_ == autre.jour_
        && debut_ == autre.debut_
        && fin_ == autre.fin_;
}
std::ostream& operator<<(std::ostream& flux, const Creneau& creneau) {
    static const char* noms[] = {
        "Lundi", "Mardi", "Mercredi", "Jeudi", "Vendredi", "Samedi"
    };
    flux << noms[static_cast<int>(creneau.jour())] << ' '
         << creneau.debut() / 60 << 'h'
         << (creneau.debut() % 60 < 10 ? "0" : "")
         << creneau.debut() % 60 << " - "
         << creneau.fin() / 60 << 'h'
         << (creneau.fin() % 60 < 10 ? "0" : "")
         << creneau.fin() % 60;
    return flux;
}