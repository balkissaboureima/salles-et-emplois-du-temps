#include "Enseignant.hpp"

#include <iostream>

Enseignant::Enseignant()
    : nom(""), specialite("") {
}

Enseignant::Enseignant(const std::string& nom, const std::string& specialite)
    : nom(nom), specialite(specialite) {
}

std::string Enseignant::getNom() const {
    return nom;
}

std::string Enseignant::getSpecialite() const {
    return specialite;
}

void Enseignant::afficher() const {
    std::cout << nom << " (" << specialite << ")";
}