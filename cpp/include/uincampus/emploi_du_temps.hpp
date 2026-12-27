#pragma once
#include <stdexcept>
#include <string>
#include <vector>

#include "uincampus/salle.hpp"
#include "uincampus/seance.hpp"

namespace uin {

class ConflitException : public std::runtime_error {
public:
    explicit ConflitException(const std::string& message)
        : std::runtime_error(message) {}
};

class EmploiDuTemps {
public:
    void ajouter_salle(const Salle& salle);
    void ajouter_seance(const Seance& seance);

    [[nodiscard]] const std::vector<Salle>& salles() const;
    [[nodiscard]] const std::vector<Seance>& seances() const;
    [[nodiscard]] std::vector<Seance> seances_du_groupe(const std::string& groupe) const;
    [[nodiscard]] std::vector<Seance> seances_de_enseignant(const std::string& enseignant) const;
    [[nodiscard]] std::vector<Seance> seances_de_salle(const std::string& code_salle) const;

private:
    [[nodiscard]] const Salle* trouver_salle(const std::string& code) const;
    std::vector<Salle> salles_;
    std::vector<Seance> seances_;
};

} // namespace uin
