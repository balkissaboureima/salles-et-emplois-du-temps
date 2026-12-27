#include "Seance.hpp"

Seance::Seance(Groupe groupe, Matiere matiere, Creneau creneau,
               Enseignant enseignant, Salle salle)
    : groupe_(groupe), matiere_(matiere), creneau_(creneau),
      enseignant_(enseignant), salle_(salle) {
}

const Groupe& Seance::groupe() const {
    return groupe_;
}

const Matiere& Seance::matiere() const {
    return matiere_;
}

const Creneau& Seance::creneau() const {
    return creneau_;
}

const Enseignant& Seance::enseignant() const {
    return enseignant_;
}

const Salle& Seance::salle() const {
    return salle_;
}

bool Seance::conflitAvec(const Seance& autre) const {
    if (!creneau_.chevauche(autre.creneau_)) {
        return false;
    }
    return groupe_ == autre.groupe_
        || enseignant_.getNom() == autre.enseignant_.getNom()
        || salle_.getNom() == autre.salle_.getNom();
}

std::ostream& operator<<(std::ostream& flux, const Seance& seance) {
    flux << seance.creneau() << " | " << seance.groupe()
         << " | " << seance.matiere()
         << " | Prof : " << seance.enseignant().getNom()
         << " | Salle : " << seance.salle().getNom();
    return flux;
}