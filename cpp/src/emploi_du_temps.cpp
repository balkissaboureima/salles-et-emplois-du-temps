#include "uincampus/emploi_du_temps.hpp"

namespace uin {

void EmploiDuTemps::ajouter_salle(const Salle& salle) {
    if (trouver_salle(salle.code()) != nullptr) {
        throw ConflitException("Salle deja existante: " + salle.code());
    }
    salles_.push_back(salle);
}

void EmploiDuTemps::ajouter_seance(const Seance& seance) {
    const Salle* salle = trouver_salle(seance.code_salle());
    if (salle == nullptr) {
        throw ConflitException("Salle inconnue: " + seance.code_salle());
    }
    if (!salle->peut_accueillir(seance.effectif())) {
        throw ConflitException("Capacite insuffisante dans " + salle->code()
            + " pour " + std::to_string(seance.effectif()) + " etudiants");
    }
    if (!seance.equipement_requis().empty()
        && !salle->a_equipement(seance.equipement_requis())) {
        throw ConflitException("Equipement manquant dans " + salle->code()
            + ": " + seance.equipement_requis());
    }
    for (const auto& autre : seances_) {
        if (!seance.creneau().chevauche(autre.creneau())) {
            continue;
        }
        if (seance.code_salle() == autre.code_salle()) {
            throw ConflitException("Conflit de salle: " + seance.code_salle()
                + " deja occupee " + autre.creneau().to_string());
        }
        if (seance.enseignant() == autre.enseignant()) {
            throw ConflitException("Conflit enseignant: " + seance.enseignant()
                + " deja en cours " + autre.creneau().to_string());
        }
        if (seance.groupe() == autre.groupe()) {
            throw ConflitException("Conflit groupe: " + seance.groupe()
                + " deja en cours " + autre.creneau().to_string());
        }
    }
    seances_.push_back(seance);
}

const std::vector<Salle>& EmploiDuTemps::salles() const { return salles_; }
const std::vector<Seance>& EmploiDuTemps::seances() const { return seances_; }

std::vector<Seance> EmploiDuTemps::seances_du_groupe(const std::string& groupe) const {
    std::vector<Seance> resultat;
    for (const auto& seance : seances_) {
        if (seance.groupe() == groupe) resultat.push_back(seance);
    }
    return resultat;
}

std::vector<Seance> EmploiDuTemps::seances_de_enseignant(const std::string& enseignant) const {
    std::vector<Seance> resultat;
    for (const auto& seance : seances_) {
        if (seance.enseignant() == enseignant) resultat.push_back(seance);
    }
    return resultat;
}

std::vector<Seance> EmploiDuTemps::seances_de_salle(const std::string& code_salle) const {
    std::vector<Seance> resultat;
    for (const auto& seance : seances_) {
        if (seance.code_salle() == code_salle) resultat.push_back(seance);
    }
    return resultat;
}

const Salle* EmploiDuTemps::trouver_salle(const std::string& code) const {
    for (const auto& salle : salles_) {
        if (salle.code() == code) return &salle;
    }
    return nullptr;
}

} // namespace uin
