#pragma once
#include <string>
#include <vector>

namespace uin {

class Salle {
public:
    Salle(std::string code, std::string batiment, int capacite,
          std::vector<std::string> equipements = {});

    [[nodiscard]] const std::string& code() const;
    [[nodiscard]] const std::string& batiment() const;
    [[nodiscard]] int capacite() const;
    [[nodiscard]] const std::vector<std::string>& equipements() const;
    [[nodiscard]] bool peut_accueillir(int effectif) const;
    [[nodiscard]] bool a_equipement(const std::string& equipement) const;
    [[nodiscard]] std::string to_string() const;

private:
    std::string code_;
    std::string batiment_;
    int capacite_;
    std::vector<std::string> equipements_;
};

} // namespace uin
