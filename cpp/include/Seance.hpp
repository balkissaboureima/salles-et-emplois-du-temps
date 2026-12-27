#pragma once

#include "Creneau.hpp"
#include "Enseignant.hpp"
#include "Groupe.hpp"
#include "Matiere.hpp"
#include "Salle.hpp"

#include <ostream>

class Seance {
public:
    Seance(Groupe groupe, Matiere matiere, Creneau creneau,
           Enseignant enseignant, Salle salle);

    const Groupe& groupe() const;
    const Matiere& matiere() const;
    const Creneau& creneau() const;
    const Enseignant& enseignant() const;
    const Salle& salle() const;

    bool conflitAvec(const Seance& autre) const;

private:
    Groupe groupe_;
    Matiere matiere_;
    Creneau creneau_;
    Enseignant enseignant_;
    Salle salle_;
};

std::ostream& operator<<(std::ostream& flux, const Seance& seance);