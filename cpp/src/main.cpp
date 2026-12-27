#include "Creneau.hpp"
#include "EmploiDuTemps.hpp"
#include "Enseignant.hpp"
#include "Groupe.hpp"
#include "Matiere.hpp"
#include "Salle.hpp"
#include "Seance.hpp"

#include <array>
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::vector<std::string> facultes = {
        "FAST", "FST", "FSEG", "FLSH", "FSGP", "FSS"
    };

    std::vector<Niveau> niveaux = {
        Niveau::Licence1, Niveau::Licence2, Niveau::Licence3,
        Niveau::Master1, Niveau::Master2
    };

    std::vector<std::vector<std::array<std::string, 3>>> donnees = {
        {{"Algorithmique", "INF101", "Dr Amadou Maiga"},
         {"Mathematiques", "MAT101", "Dr Fatima Diallo"},
         {"Physique", "PHY101", "Dr Ibrahim Toure"}},
        {{"Chimie", "CHI101", "Dr Aicha Barry"},
         {"Biologie", "BIO101", "Dr Moussa Keita"},
         {"Geologie", "GEO101", "Dr Mariam Sow"}},
        {{"Economie", "ECO101", "Dr Oumar Bah"},
         {"Comptabilite", "CPT101", "Mme Aminata Fall"},
         {"Marketing", "MKT101", "Dr Sekou Camara"}},
        {{"Litterature", "LIT101", "Dr Fatoumata Ndiaye"},
         {"Histoire", "HIS101", "Dr Abdoulaye Diop"},
         {"Philosophie", "PHI101", "Dr Kadidiatou Bah"}},
        {{"Droit civil", "DRO101", "Me Mamadou Sy"},
         {"Science politique", "POL101", "Dr Rokia Traore"},
         {"Droit penal", "DRO201", "Me Issa Coulibaly"}},
        {{"Anatomie", "MED101", "Dr Aissata Konate"},
         {"Physiologie", "MED201", "Dr Bakary Diarra"},
         {"Pharmacologie", "MED301", "Dr Nana Toure"}}
    };

    std::vector<Jour> jours = {
        Jour::Lundi, Jour::Mardi, Jour::Mercredi, Jour::Jeudi, Jour::Vendredi
    };

    EmploiDuTemps emploi;
    int acceptees = 0;
    int refusees = 0;

    for (std::size_t f = 0; f < facultes.size(); ++f) {
        Salle salle("Amphi " + facultes[f], "Batiment " + facultes[f], 200);

        for (std::size_t n = 0; n < niveaux.size(); ++n) {
            Groupe groupe(facultes[f], niveaux[n], 60);

            for (std::size_t m = 0; m < donnees[f].size(); ++m) {
                Matiere matiere(donnees[f][m][0], donnees[f][m][1], TypeMatiere::Cours);
                Enseignant prof(donnees[f][m][2], donnees[f][m][0]);
                int debut = (m == 2) ? 14 : 8 + static_cast<int>(m) * 2;
                Creneau creneau(jours[n], debut, debut + 2);

                Seance seance(groupe, matiere, creneau, prof, salle);
                if (emploi.ajouter(seance)) {
                    ++acceptees;
                } else {
                    ++refusees;
                }
            }
        }
    }

    std::cout << "=== EMPLOIS DU TEMPS : 6 FACULTES, LICENCE 1 A MASTER 2 ===" << std::endl;
    std::cout << emploi;
    std::cout << "Seances acceptees : " << acceptees << std::endl;
    std::cout << "Seances refusees (conflit) : " << refusees << std::endl;

    return 0;
}