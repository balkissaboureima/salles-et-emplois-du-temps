#pragma once

#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

#include "Salle.hpp"
#include "Seance.hpp"

namespace uin::salles {

// Exception métier : une planification est refusée, avec la raison.
class ConflitException : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

// Le planning complet. Invariant : les codes de salles sont uniques et
// aucune séance acceptée n'est en conflit avec une autre.
class Planning {
public:
    void ajouterSalle(Salle salle);
    void planifier(std::unique_ptr<Seance> seance);

    const std::vector<Salle>& salles() const noexcept { return salles_; }
    std::optional<Salle> chercherSalle(const std::string& code) const;

    std::vector<const Seance*> emploiGroupe(const std::string& groupe) const;
    std::vector<const Seance*> emploiEnseignant(const std::string& enseignant) const;
    std::vector<const Seance*> emploiSalle(const std::string& salle) const;

    void chargerSalles(const std::string& chemin);
    void chargerSeances(const std::string& chemin);
    void sauvegarderSalles(const std::string& chemin) const;
    void sauvegarderSeances(const std::string& chemin) const;
    void exporterEmploiGroupe(const std::string& groupe, const std::string& chemin) const;

private:
    std::vector<Salle> salles_;
    std::vector<std::unique_ptr<Seance>> seances_;
};

}  // namespace uin::salles
