#include "Seance.hpp"

#include <ostream>
#include <utility>

Seance::Seance(Groupe groupe, Matiere matiere, Creneau creneau)
    : groupe_(std::move(groupe)),
      matiere_(std::move(matiere)),
      creneau_(creneau) {}

const Groupe& Seance::groupe() const { return groupe_; }
const Matiere& Seance::matiere() const { return matiere_; }
const Creneau& Seance::creneau() const { return creneau_; }
bool Seance::conflitAvec(const Seance& autre) const {
    return groupe_ == autre.groupe_ && creneau_.chevauche(autre.creneau_);
}

std::ostream& operator<<(std::ostream& flux, const Seance& seance) {
    return flux << seance.creneau() << " | " << seance.groupe()
                << " | " << seance.matiere();
}