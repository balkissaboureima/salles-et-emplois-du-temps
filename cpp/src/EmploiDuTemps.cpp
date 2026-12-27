#include "EmploiDuTemps.hpp"

#include <ostream>

bool EmploiDuTemps::ajouter(const Seance& seance) {
    for (const Seance& existante : seances_) {
        if (seance.conflitAvec(existante)) {
            return false;
        }
    }
    seances_.push_back(seance);
    return true;
}
std::vector<Seance> EmploiDuTemps::seancesDuGroupe(const Groupe& groupe) const {
    std::vector<Seance> resultat;
    for (const Seance& seance : seances_) {
        if (seance.groupe() == groupe) {
            resultat.push_back(seance);
        }
    }
    return resultat;
}

const std::vector<Seance>& EmploiDuTemps::seances() const {
    return seances_;
}
std::ostream& operator<<(std::ostream& flux, const EmploiDuTemps& emploi) {
    for (const Seance& seance : emploi.seances()) {
        flux << seance << '\n';
    }
    return flux;
}