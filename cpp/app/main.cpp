#include "Planning.hpp"

#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using namespace uin::salles;

namespace {

std::string lireTexte(const std::string& question) {
    std::cout << question;
    std::string ligne;
    std::getline(std::cin, ligne);
    return ligne;
}

int lireEntier(const std::string& question) {
    while (true) {
        const std::string ligne = lireTexte(question);
        try {
            std::size_t lu = 0;
            const int valeur = std::stoi(ligne, &lu);
            if (lu == ligne.size()) {
                return valeur;
            }
        } catch (const std::exception&) {
        }
        std::cout << "Nombre invalide, réessaie.\n";
    }
}

bool lireOuiNon(const std::string& question) {
    const std::string reponse = lireTexte(question);
    return reponse == "oui" || reponse == "o" || reponse == "1";
}

int lireHeure(const std::string& question) {
    while (true) {
        const std::string ligne = lireTexte(question);
        try {
            const std::size_t separateur = ligne.find_first_of("h:");
            const std::string avant = ligne.substr(0, separateur);
            const std::string apres =
                separateur == std::string::npos ? "" : ligne.substr(separateur + 1);
            const int heures = std::stoi(avant);
            const int minutes = apres.empty() ? 0 : std::stoi(apres);
            if (heures >= 0 && heures <= 23 && minutes >= 0 && minutes <= 59) {
                return heures * 60 + minutes;
            }
        } catch (const std::exception&) {
        }
        std::cout << "Heure invalide, exemple : 8h30\n";
    }
}

Jour choisirJour() {
    std::cout << "1 Lundi, 2 Mardi, 3 Mercredi, 4 Jeudi, 5 Vendredi, 6 Samedi\n";
    switch (lireEntier("Jour : ")) {
        case 1: return Jour::Lundi;
        case 2: return Jour::Mardi;
        case 3: return Jour::Mercredi;
        case 4: return Jour::Jeudi;
        case 5: return Jour::Vendredi;
        case 6: return Jour::Samedi;
        default: throw std::invalid_argument("Jour inconnu");
    }
}

std::string choisirType() {
    std::cout << "1 Cours, 2 TD, 3 TP\n";
    switch (lireEntier("Type de séance : ")) {
        case 1: return "Cours";
        case 2: return "TD";
        case 3: return "TP";
        default: throw std::invalid_argument("Type de séance inconnu");
    }
}

void afficherSeances(const std::string& titre, const std::vector<const Seance*>& seances) {
    std::cout << '\n' << titre << '\n';
    if (seances.empty()) {
        std::cout << "Aucune séance.\n";
        return;
    }
    for (const Seance* seance : seances) {
        std::cout << "- " << *seance << '\n';
    }
}

void ajouterSalle(Planning& planning) {
    const std::string code = lireTexte("Code de la salle : ");
    const std::string batiment = lireTexte("Bâtiment : ");
    const int capacite = lireEntier("Capacité : ");
    const bool video = lireOuiNon("Vidéoprojecteur (oui/non) : ");
    const int postes = lireEntier("Postes informatiques : ");
    planning.ajouterSalle(Salle(code, batiment, capacite, video, postes));
    std::cout << "Salle ajoutée.\n";
}

void planifierSeance(Planning& planning) {
    const std::string type = choisirType();
    const std::string ue = lireTexte("UE : ");
    const std::string enseignant = lireTexte("Enseignant : ");
    const std::string groupe = lireTexte("Groupe : ");
    const std::string salle = lireTexte("Salle : ");
    const Jour jour = choisirJour();
    const int debut = lireHeure("Heure de début, exemple 8h00 : ");
    const int fin = lireHeure("Heure de fin, exemple 10h00 : ");
    const int effectif = lireEntier("Effectif : ");
    planning.planifier(creerSeance(type, ue, enseignant, groupe, salle,
                                   Creneau(jour, debut, fin), effectif));
    std::cout << "Séance planifiée.\n";
}

}  // namespace

int main() {
    Planning planning;
    try {
        planning.chargerSalles("donnees/salles.csv");
        planning.chargerSeances("donnees/seances.csv");
        std::cout << "Données chargées depuis donnees/.\n";
    } catch (const std::exception& erreur) {
        std::cout << "Démarrage sans données : " << erreur.what() << '\n';
    }

    while (true) {
        std::cout << "\n=== Salles et emplois du temps ===\n"
                  << "1 Lister les salles\n"
                  << "2 Ajouter une salle\n"
                  << "3 Planifier une séance\n"
                  << "4 Emploi du temps d'un groupe\n"
                  << "5 Emploi du temps d'un enseignant\n"
                  << "6 Emploi du temps d'une salle\n"
                  << "7 Exporter l'emploi d'un groupe en CSV\n"
                  << "8 Sauvegarder\n"
                  << "0 Quitter\n";
        const int choix = lireEntier("Choix : ");
        if (choix == 0) {
            break;
        }
        try {
            switch (choix) {
                case 1:
                    std::cout << "\nSalles :\n";
                    for (const Salle& salle : planning.salles()) {
                        std::cout << "- " << salle << '\n';
                    }
                    break;
                case 2:
                    ajouterSalle(planning);
                    break;
                case 3:
                    planifierSeance(planning);
                    break;
                case 4: {
                    const std::string groupe = lireTexte("Groupe : ");
                    afficherSeances("Emploi du temps de " + groupe,
                                    planning.emploiGroupe(groupe));
                    break;
                }
                case 5: {
                    const std::string enseignant = lireTexte("Enseignant : ");
                    afficherSeances("Emploi du temps de " + enseignant,
                                    planning.emploiEnseignant(enseignant));
                    break;
                }
                case 6: {
                    const std::string salle = lireTexte("Salle : ");
                    afficherSeances("Emploi du temps de la salle " + salle,
                                    planning.emploiSalle(salle));
                    break;
                }
                case 7: {
                    const std::string groupe = lireTexte("Groupe : ");
                    std::string chemin = lireTexte("Fichier CSV, vide pour donnees/emploi.csv : ");
                    if (chemin.empty()) {
                        chemin = "donnees/emploi.csv";
                    }
                    planning.exporterEmploiGroupe(groupe, chemin);
                    std::cout << "Export écrit dans " << chemin << '\n';
                    break;
                }
                case 8:
                    planning.sauvegarderSalles("donnees/salles.csv");
                    planning.sauvegarderSeances("donnees/seances.csv");
                    std::cout << "Données sauvegardées.\n";
                    break;
                default:
                    std::cout << "Choix inconnu.\n";
                    break;
            }
        } catch (const std::exception& erreur) {
            std::cout << "Refusé : " << erreur.what() << '\n';
        }
    }
    std::cout << "Au revoir.\n";
    return 0;
}
