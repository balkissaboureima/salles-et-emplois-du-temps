#pragma once
#include <string>

namespace uin {

class Creneau {
public:
    Creneau(std::string jour, int debut_minutes, int fin_minutes);

    [[nodiscard]] const std::string& jour() const;
    [[nodiscard]] int debut_minutes() const;
    [[nodiscard]] int fin_minutes() const;
    [[nodiscard]] bool chevauche(const Creneau& autre) const;
    [[nodiscard]] std::string to_string() const;

private:
    std::string jour_;
    int debut_minutes_;
    int fin_minutes_;
};

} // namespace uin
