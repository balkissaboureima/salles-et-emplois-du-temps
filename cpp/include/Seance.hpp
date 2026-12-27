#pragma once

#include <memory>
#include <ostream>
#include <stdexcept>
#include <string>
#include <utility>

#include "Creneau.hpp"

namespace uin::salles {

// Une séance planifiée. Invariant : UE, enseignant, groupe et salle non vides,
// effectif > 0. Classe abstraite : seules ses filles peuvent être créées.
class Seance {
public:
    Seance(std::string ue, std::string enseignant, std::string groupe,
           std::string salle, Creneau creneau, int effectif)
        : ue_(std::move(ue)),
          enseignant_(std::move(enseignant)),
          groupe_(std::move(groupe)),
          salle_(std::move(salle)),
          creneau_(creneau),
          effectif_(effectif) {
        if (ue_.empty() || enseignant_.empty() || groupe_.empty() || salle_.empty()) {
            throw std::invalid_argument("UE, enseignant, groupe et salle sont obligatoires");
        }
        if (effectif_ <= 0) {
            throw std::invalid_argument("L'effectif doit être positif");
        }
    }

    virtual ~Seance() = default;

    virtual std::string type() const = 0;
    virtual std::string equipementRequis() const = 0;

    const std::string& ue() const noexcept { return ue_; }
    const std::string& enseignant() const noexcept { return enseignant_; }
    const std::string& groupe() const noexcept { return groupe_; }
    const std::string& salle() const noexcept { return salle_; }
    const Creneau& creneau() const noexcept { return creneau_; }
    int effectif() const noexcept { return effectif_; }

private:
    std::string ue_;
    std::string enseignant_;
    std::string groupe_;
    std::string salle_;
    Creneau creneau_;
    int effectif_;
};

// Un cours magistral. Aucun équipement obligatoire.
class Cours final : public Seance {
public:
    using Seance::Seance;
    std::string type() const override { return "Cours"; }
    std::string equipementRequis() const override { return ""; }
};

// Un travaux dirigés. Aucun équipement obligatoire.
class TD final : public Seance {
public:
    using Seance::Seance;
    std::string type() const override { return "TD"; }
    std::string equipementRequis() const override { return ""; }
};

// Un travaux pratiques. Exige des postes informatiques.
class TP final : public Seance {
public:
    using Seance::Seance;
    std::string type() const override { return "TP"; }
    std::string equipementRequis() const override { return "postes"; }
};

inline std::unique_ptr<Seance> creerSeance(const std::string& type, std::string ue,
                                           std::string enseignant, std::string groupe,
                                           std::string salle, Creneau creneau, int effectif) {
    if (type == "Cours") {
        return std::make_unique<Cours>(std::move(ue), std::move(enseignant),
                                       std::move(groupe), std::move(salle), creneau, effectif);
    }
    if (type == "TD") {
        return std::make_unique<TD>(std::move(ue), std::move(enseignant),
                                    std::move(groupe), std::move(salle), creneau, effectif);
    }
    if (type == "TP") {
        return std::make_unique<TP>(std::move(ue), std::move(enseignant),
                                    std::move(groupe), std::move(salle), creneau, effectif);
    }
    throw std::invalid_argument("Type de séance inconnu : " + type);
}

inline std::ostream& operator<<(std::ostream& os, const Seance& seance) {
    return os << seance.creneau() << " | " << seance.type() << ' ' << seance.ue()
              << " | " << seance.enseignant() << " | " << seance.groupe()
              << " | salle " << seance.salle() << " | " << seance.effectif() << " étudiants";
}

}  // namespace uin::salles
