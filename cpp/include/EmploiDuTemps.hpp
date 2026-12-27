#pragma once

#include <iosfwd>
#include <vector>

#include "Groupe.hpp"
#include "Seance.hpp"

class EmploiDuTemps {
public:
    bool ajouter(const Seance& seance);

    std::vector<Seance> seancesDuGroupe(const Groupe& groupe) const;
    const std::vector<Seance>& seances() const;
    private:
    std::vector<Seance> seances_;
};

std::ostream& operator<<(std::ostream& flux, const EmploiDuTemps& emploi);