#pragma once

#include <iosfwd>

enum class Jour { Lundi, Mardi, Mercredi, Jeudi, Vendredi, Samedi };

class Creneau {
public:
    Creneau(Jour jour, int debut, int fin);

    Jour jour() const;
    int debut() const;
    int fin() const;
    bool chevauche(const Creneau& autre) const;

    bool operator==(const Creneau& autre) const;

private:
    Jour jour_;
    int debut_;
    int fin_;
};

std::ostream& operator<<(std::ostream& flux, const Creneau& creneau);