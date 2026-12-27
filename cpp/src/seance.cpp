#include "uincampus/seance.hpp"

#include <stdexcept>
#include <utility>

namespace uin {

Seance::Seance(std::string code_ue, std::string enseignant, std::string groupe,
               int effectif, std::string code_salle, Creneau creneau,
               std::string equipement_requis)
    : code_ue_(std::move(code_ue)), enseignant_(std::move(enseignant)),
      groupe_(std::move(groupe)), effectif_(effectif),
      code_salle_(std::move(code_salle)), creneau_(std::move(creneau)),
      equipement_requis_(std::move(equipement_requis)) {
    if (code_ue_.empty() || enseignant_.empty() || groupe_.empty() || code_salle_.empty()) {
        throw std::invalid_argument("Seance incomplete");
    }
    if (effectif_ <= 0) {
        throw std::invalid_argument("Effectif de seance invalide");
    }
}

const std::string& Seance::code_ue() const { return code_ue_; }
const std::string& Seance::enseignant() const { return enseignant_; }
const std::string& Seance::groupe() const { return groupe_; }
int Seance::effectif() const { return effectif_; }
const std::string& Seance::code_salle() const { return code_salle_; }
const Creneau& Seance::creneau() const { return creneau_; }
const std::string& Seance::equipement_requis() const { return equipement_requis_; }

std::string Seance::to_string() const {
    return creneau_.to_string() + " | " + code_salle_ + " | " + code_ue_
        + " | " + groupe_ + " (" + std::to_string(effectif_) + " etudiants)"
        + " | " + enseignant_;
}

} // namespace uin
