#pragma once

#include <ostream>
#include <stdexcept>
#include <string>
#include <utility>

namespace uin::salles {

// Une salle de cours. Invariant : code non vide, capacité > 0, postes >= 0.
class Salle {
public:
    Salle(std::string code, std::string batiment, int capacite,
          bool videoprojecteur, int postes)
        : code_(std::move(code)),
          batiment_(std::move(batiment)),
          capacite_(capacite),
          videoprojecteur_(videoprojecteur),
          postes_(postes) {
        if (code_.empty()) {
            throw std::invalid_argument("Le code de la salle ne peut pas être vide");
        }
        if (capacite_ <= 0) {
            throw std::invalid_argument("La capacité doit être positive");
        }
        if (postes_ < 0) {
            throw std::invalid_argument("Le nombre de postes ne peut pas être négatif");
        }
    }

    const std::string& code() const noexcept { return code_; }
    const std::string& batiment() const noexcept { return batiment_; }
    int capacite() const noexcept { return capacite_; }
    bool videoprojecteur() const noexcept { return videoprojecteur_; }
    int postes() const noexcept { return postes_; }

    bool convient(int effectif, const std::string& equipement) const {
        if (effectif > capacite_) return false;
        if (equipement.empty()) return true;
        if (equipement == "videoprojecteur") return videoprojecteur_;
        if (equipement == "postes") return postes_ > 0;
        return false;
    }

    bool operator==(const Salle& autre) const noexcept { return code_ == autre.code_; }

private:
    std::string code_;
    std::string batiment_;
    int capacite_;
    bool videoprojecteur_;
    int postes_;
};

inline std::ostream& operator<<(std::ostream& os, const Salle& salle) {
    os << salle.code() << " (" << salle.batiment() << ", " << salle.capacite() << " places";
    if (salle.videoprojecteur()) os << ", vidéoprojecteur";
    if (salle.postes() > 0) os << ", " << salle.postes() << " postes";
    return os << ')';
}

}  // namespace uin::salles
