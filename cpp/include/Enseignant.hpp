#pragma once

#include <string>

class Enseignant {
private:
    std::string nom;
    std::string specialite;

public:
    Enseignant();
    Enseignant(const std::string& nom, const std::string& specialite);

    std::string getNom() const;
    std::string getSpecialite() const;

    void afficher() const;
};