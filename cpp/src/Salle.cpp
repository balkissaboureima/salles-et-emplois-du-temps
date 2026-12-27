#include "Salle.hpp"

#include <iostream>

Salle::Salle()
    : nom(""), batiment(""), capacite(0) {
}

Salle::Salle(const std::string& nom, const std::string& batiment, int capacite)
    : nom(nom), batiment(batiment), capacite(capacite) {
}

std::string Salle::getNom() const {
    return nom;
}

std::string Salle::getBatiment() const {
    return batiment;
}

int Salle::getCapacite() const {
    return capacite;
}

void Salle::afficher() const {
    std::cout << nom << " (" << batiment << ", " << capacite << " places)";
}