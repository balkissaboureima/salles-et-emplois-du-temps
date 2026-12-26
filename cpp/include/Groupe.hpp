#pragma once

#include <iosfwd>
#include <string>

enum class Niveau {
    Licence1, Licence2, Licence3, Master1, Master2
};

class Groupe {
public:
    Groupe(std::string faculte, Niveau niveau, int effectif);

    const std::string& faculte() const;
    Niveau niveau() const;
    int effectif() const;
    std::string nom() const;

    bool operator==(const Groupe& autre) const;

private:
    std::string faculte_;
    Niveau niveau_;
    int effectif_;
};

std::ostream& operator<<(std::ostream& flux, const Groupe& groupe);