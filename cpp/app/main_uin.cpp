#include <iostream>
#include <string>

#include "uincampus/creneau.hpp"
#include "uincampus/csv_edt.hpp"
#include "uincampus/emploi_du_temps.hpp"
#include "uincampus/salle.hpp"
#include "uincampus/seance.hpp"

using namespace uin;

void afficher(const std::string& titre, const std::vector<Seance>& seances) {
    std::cout << "\n" << titre << "\n";
    if (seances.empty()) {
        std::cout << "  Aucune seance\n";
    }
    for (const auto& seance : seances) {
        std::cout << "  " << seance.to_string() << "\n";
    }
}

int main() {
    EmploiDuTemps edt;
    edt.ajouter_salle(Salle("A101", "Batiment A", 60, {"videoprojecteur"}));
    edt.ajouter_salle(Salle("TP1", "Batiment B", 30, {"ordinateurs"}));
    edt.ajouter_salle(Salle("AMPHI1", "Batiment A", 200, {"videoprojecteur", "micro"}));

    edt.ajouter_seance(Seance("INF101", "M. Diallo", "L2 Info G1", 45, "A101",
                              Creneau("Lundi", 8 * 60, 10 * 60), "videoprojecteur"));
    edt.ajouter_seance(Seance("INF102", "Mme Sow", "L2 Info G1", 25, "TP1",
                              Creneau("Lundi", 10 * 60, 12 * 60), "ordinateurs"));
    edt.ajouter_seance(Seance("MAT101", "M. Ba", "L2 Info G2", 50, "A101",
                              Creneau("Mardi", 8 * 60, 10 * 60)));

    std::cout << "=== Test conflit volontaire ===\n";
    try {
        edt.ajouter_seance(Seance("INF103", "Mme Ndiaye", "L2 Info G2", 40, "A101",
                                  Creneau("Lundi", 9 * 60, 11 * 60)));
        std::cout << "ERREUR: le conflit aurait du etre refuse\n";
    } catch (const ConflitException& e) {
        std::cout << "Conflit refuse comme prevu: " << e.what() << "\n";
    }

    int choix = -1;
    while (choix != 0) {
        std::cout << "\n=== UIN-Campus: Salles et emplois du temps ===\n"
                  << "1. Afficher les salles\n"
                  << "2. Emploi du temps de L2 Info G1\n"
                  << "3. Emploi du temps de M. Diallo\n"
                  << "4. Occupation de la salle A101\n"
                  << "5. Exporter en CSV\n"
                  << "0. Quitter\n"
                  << "Votre choix: ";
        if (!(std::cin >> choix)) break;

        if (choix == 1) {
            std::cout << "\nSalles:\n";
            for (const auto& salle : edt.salles()) {
                std::cout << "  " << salle.to_string() << "\n";
            }
        } else if (choix == 2) {
            afficher("L2 Info G1:", edt.seances_du_groupe("L2 Info G1"));
        } else if (choix == 3) {
            afficher("M. Diallo:", edt.seances_de_enseignant("M. Diallo"));
        } else if (choix == 4) {
            afficher("Salle A101:", edt.seances_de_salle("A101"));
        } else if (choix == 5) {
            try {
                sauvegarder_csv(edt, "donnees/export-salles.csv", "donnees/export-seances.csv");
                std::cout << "Export CSV fait dans donnees/export-salles.csv et donnees/export-seances.csv\n";
            } catch (const std::exception& e) {
                std::cout << "Erreur d'export : " << e.what() << "\n";
            }
        }
    }
    return 0;
}
