#pragma once

#include <ostream>
#include <stdexcept>
#include <string>

namespace uin::salles {

enum class Jour { Lundi, Mardi, Mercredi, Jeudi, Vendredi, Samedi };

inline std::string nomJour(Jour jour) {
    switch (jour) {
        case Jour::Lundi: return "Lundi";
        case Jour::Mardi: return "Mardi";
        case Jour::Mercredi: return "Mercredi";
        case Jour::Jeudi: return "Jeudi";
        case Jour::Vendredi: return "Vendredi";
        case Jour::Samedi: return "Samedi";
    }
    throw std::invalid_argument("Jour inconnu");
}

inline Jour jourDepuisTexte(const std::string& texte) {
    if (texte == "Lundi") return Jour::Lundi;
    if (texte == "Mardi") return Jour::Mardi;
    if (texte == "Mercredi") return Jour::Mercredi;
    if (texte == "Jeudi") return Jour::Jeudi;
    if (texte == "Vendredi") return Jour::Vendredi;
    if (texte == "Samedi") return Jour::Samedi;
    throw std::invalid_argument("Jour inconnu : " + texte);
}

inline std::string heureTexte(int minutes) {
    const int heures = minutes / 60;
    const int reste = minutes % 60;
    return (heures < 10 ? "0" : "") + std::to_string(heures) + "h" +
           (reste < 10 ? "0" : "") + std::to_string(reste);
}

// Un créneau horaire. Invariant : 0 <= début < fin <= 24h, en minutes.
class Creneau {
public:
    Creneau(Jour jour, int debut, int fin) : jour_(jour), debut_(debut), fin_(fin) {
        if (debut < 0 || fin > 24 * 60 || debut >= fin) {
            throw std::invalid_argument("Créneau invalide : le début doit être avant la fin");
        }
    }

    Jour jour() const noexcept { return jour_; }
    int debut() const noexcept { return debut_; }
    int fin() const noexcept { return fin_; }

    bool chevauche(const Creneau& autre) const noexcept {
        return jour_ == autre.jour_ && debut_ < autre.fin_ && autre.debut_ < fin_;
    }

    bool operator==(const Creneau& autre) const = default;

private:
    Jour jour_;
    int debut_;
    int fin_;
};

inline std::ostream& operator<<(std::ostream& os, const Creneau& creneau) {
    return os << nomJour(creneau.jour()) << ' ' << heureTexte(creneau.debut())
              << '-' << heureTexte(creneau.fin());
}

}  // namespace uin::salles
