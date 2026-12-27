#pragma once

#include <string>

class Salle {
private:
    std::string nom;
    std::string batiment;
    int capacite;

public:
    Salle();
    Salle(const std::string& nom, const std::string& batiment, int capacite);

    std::string getNom() const;
    std::string getBatiment() const;
    int getCapacite() const;

    void afficher() const;
};