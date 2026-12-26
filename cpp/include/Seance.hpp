#pragma once

#include <iosfwd>

#include "Creneau.hpp"
#include "Groupe.hpp"
#include "Matiere.hpp"

class Seance {
public:
    Seance(Groupe groupe, Matiere matiere, Creneau creneau);

    const Groupe& groupe() const;
    const Matiere& matiere() const;
    const Creneau& creneau() const;
    bool conflitAvec(const Seance& autre) const;

private:
    Groupe groupe_;
    Matiere matiere_;
    Creneau creneau_;
};

std::ostream& operator<<(std::ostream& flux, const Seance& seance);