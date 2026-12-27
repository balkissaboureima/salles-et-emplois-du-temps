#include "uincampus/creneau.hpp"

#include <stdexcept>
#include <utility>

namespace uin {

Creneau::Creneau(std::string jour, int debut_minutes, int fin_minutes)
    : jour_(std::move(jour)), debut_minutes_(debut_minutes), fin_minutes_(fin_minutes) {
    if (jour_.empty()) {
        throw std::invalid_argument("Le jour du creneau est vide");
    }
    if (debut_minutes_ < 0 || fin_minutes_ > 24 * 60 || debut_minutes_ >= fin_minutes_) {
        throw std::invalid_argument("Horaire de creneau invalide");
    }
}

const std::string& Creneau::jour() const { return jour_; }
int Creneau::debut_minutes() const { return debut_minutes_; }
int Creneau::fin_minutes() const { return fin_minutes_; }

bool Creneau::chevauche(const Creneau& autre) const {
    return jour_ == autre.jour_
        && debut_minutes_ < autre.fin_minutes_
        && autre.debut_minutes_ < fin_minutes_;
}

std::string Creneau::to_string() const {
    auto heure = [](int minutes) {
        std::string h = std::to_string(minutes / 60);
        std::string m = std::to_string(minutes % 60);
        if (m.size() == 1) m = "0" + m;
        return h + "h" + m;
    };
    return jour_ + " " + heure(debut_minutes_) + "-" + heure(fin_minutes_);
}

} // namespace uin
