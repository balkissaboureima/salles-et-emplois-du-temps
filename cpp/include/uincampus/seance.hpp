#pragma once
#include <string>

#include "uincampus/creneau.hpp"

namespace uin {

class Seance {
public:
    Seance(std::string code_ue, std::string enseignant, std::string groupe,
           int effectif, std::string code_salle, Creneau creneau,
           std::string equipement_requis = "");

    [[nodiscard]] const std::string& code_ue() const;
    [[nodiscard]] const std::string& enseignant() const;
    [[nodiscard]] const std::string& groupe() const;
    [[nodiscard]] int effectif() const;
    [[nodiscard]] const std::string& code_salle() const;
    [[nodiscard]] const Creneau& creneau() const;
    [[nodiscard]] const std::string& equipement_requis() const;
    [[nodiscard]] std::string to_string() const;

private:
    std::string code_ue_;
    std::string enseignant_;
    std::string groupe_;
    int effectif_;
    std::string code_salle_;
    Creneau creneau_;
    std::string equipement_requis_;
};

} // namespace uin
