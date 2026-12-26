#include "Groupe.hpp"

#include <ostream>
#include <stdexcept>
#include <utility>

Groupe::Groupe(std::string faculte, Niveau niveau, int effectif)
    : faculte_(std::move(faculte)), niveau_(niveau), effectif_(effectif) {
    if (faculte_.empty()) {
        throw std::invalid_argument("Faculte invalide : chaine vide");
    }
    if (effectif_ <= 0) {
        throw std::invalid_argument("Effectif invalide : doit etre strictement positif");
    }
}

const std::string& Groupe::faculte() const { return faculte_; }
Niveau Groupe::niveau() const { return niveau_; }
int Groupe::effectif() const { return effectif_; }

std::string Groupe::nom() const {
    static const char* niveaux[] = {
        "L1", "L2", "L3", "M1", "M2"
    };
    return faculte_ + " - " + niveaux[static_cast<int>(niveau_)];
}

bool Groupe::operator==(const Groupe& autre) const {
    return faculte_ == autre.faculte_
        && niveau_ == autre.niveau_
        && effectif_ == autre.effectif_;
}

std::ostream& operator<<(std::ostream& flux, const Groupe& groupe) {
    return flux << groupe.nom() << " (" << groupe.effectif() << " etudiants)";
}