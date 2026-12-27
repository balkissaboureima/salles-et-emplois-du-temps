#include "uincampus/salle.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace uin {

Salle::Salle(std::string code, std::string batiment, int capacite,
             std::vector<std::string> equipements)
    : code_(std::move(code)), batiment_(std::move(batiment)),
      capacite_(capacite), equipements_(std::move(equipements)) {
    if (code_.empty()) {
        throw std::invalid_argument("Le code de la salle est vide");
    }
    if (capacite_ <= 0) {
        throw std::invalid_argument("La capacite de la salle doit etre positive");
    }
}

const std::string& Salle::code() const { return code_; }
const std::string& Salle::batiment() const { return batiment_; }
int Salle::capacite() const { return capacite_; }
const std::vector<std::string>& Salle::equipements() const { return equipements_; }

bool Salle::peut_accueillir(int effectif) const {
    return effectif > 0 && effectif <= capacite_;
}

bool Salle::a_equipement(const std::string& equipement) const {
    return std::find(equipements_.begin(), equipements_.end(), equipement)
        != equipements_.end();
}

std::string Salle::to_string() const {
    std::string texte = code_ + " (" + batiment_ + ", "
        + std::to_string(capacite_) + " places";
    if (!equipements_.empty()) {
        texte += ", equipements:";
        for (const auto& equipement : equipements_) {
            texte += " " + equipement;
        }
    }
    return texte + ")";
}

} // namespace uin
