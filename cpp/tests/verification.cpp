#include "Planning.hpp"

#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <string>

using namespace uin::salles;

namespace {

int reussis = 0;
int echoues = 0;

void verifier(bool condition, const std::string& nom) {
    if (condition) {
        ++reussis;
        std::cout << "OK - " << nom << '\n';
    } else {
        ++echoues;
        std::cout << "ECHEC - " << nom << '\n';
    }
}

template <typename Action>
bool refuse(Action action) {
    try {
        action();
    } catch (const std::exception&) {
        return true;
    }
    return false;
}

Planning planningBase() {
    Planning planning;
    planning.ajouterSalle(Salle("A101", "FAST", 60, true, 0));
    planning.ajouterSalle(Salle("Labo Info 1", "FAST", 30, true, 25));
    planning.ajouterSalle(Salle("B202", "FSEG", 40, false, 0));
    return planning;
}

}  // namespace

int main() {
    const Creneau matin(Jour::Lundi, 480, 600);
    verifier(matin.chevauche(Creneau(Jour::Lundi, 540, 660)),
             "chevauchement le meme jour detecte");
    verifier(!matin.chevauche(Creneau(Jour::Lundi, 600, 720)),
             "seances qui se touchent acceptees");
    verifier(!matin.chevauche(Creneau(Jour::Mardi, 480, 600)),
             "jours differents sans conflit");
    verifier(refuse([] {
                 const Creneau invalide(Jour::Lundi, 600, 480);
                 (void)invalide;
             }),
             "creneau invalide refuse");

    const Salle labo("Labo Info 1", "FAST", 30, true, 25);
    verifier(labo.convient(25, "postes"), "salle avec postes convient au TP");
    verifier(!labo.convient(35, "postes"), "capacite de salle respectee");

    Planning planning = planningBase();
    planning.planifier(creerSeance("Cours", "Algorithmique", "Dr Moussa", "Licence 1",
                                   "A101", Creneau(Jour::Lundi, 480, 600), 50));
    planning.planifier(creerSeance("TP", "Programmation", "Mme Aicha", "Licence 1",
                                   "Labo Info 1", Creneau(Jour::Lundi, 840, 960), 25));
    verifier(planning.emploiGroupe("Licence 1").size() == 2U,
             "emploi du groupe contient les 2 seances");
    verifier(planning.emploiEnseignant("Dr Moussa").size() == 1U,
             "emploi de l'enseignant correct");
    verifier(planning.emploiSalle("A101").size() == 1U, "emploi de la salle correct");

    verifier(refuse([&] {
                 planning.planifier(creerSeance("TD", "Maths", "Dr Ibrahim", "Licence 2",
                                                "A101", Creneau(Jour::Lundi, 540, 660), 30));
             }),
             "conflit de salle refuse");
    verifier(refuse([&] {
                 planning.planifier(creerSeance("TD", "Maths", "Dr Moussa", "Licence 2",
                                                "B202", Creneau(Jour::Lundi, 540, 660), 30));
             }),
             "conflit d'enseignant refuse");
    verifier(refuse([&] {
                 planning.planifier(creerSeance("TD", "Maths", "Dr Ibrahim", "Licence 1",
                                                "B202", Creneau(Jour::Lundi, 540, 660), 30));
             }),
             "conflit de groupe refuse");
    verifier(refuse([&] {
                 planning.planifier(creerSeance("Cours", "Physique", "Dr Sara", "Licence 3",
                                                "A101", Creneau(Jour::Mardi, 480, 600), 70));
             }),
             "capacite depassee refusee");
    verifier(refuse([&] {
                 planning.planifier(creerSeance("TP", "Reseaux", "Dr Sara", "Licence 3",
                                                "A101", Creneau(Jour::Mardi, 480, 600), 20));
             }),
             "TP sans postes refuse");
    verifier(refuse([&] {
                 planning.planifier(creerSeance("Cours", "Physique", "Dr Sara", "Licence 3",
                                                "Z999", Creneau(Jour::Mardi, 480, 600), 20));
             }),
             "salle inconnue refusee");

    const std::string dossier = "build/test-donnees";
    std::filesystem::create_directories(dossier);
    planning.sauvegarderSalles(dossier + "/salles.csv");
    planning.sauvegarderSeances(dossier + "/seances.csv");
    Planning relu;
    relu.chargerSalles(dossier + "/salles.csv");
    relu.chargerSeances(dossier + "/seances.csv");
    verifier(relu.salles().size() == 3U, "salles relues depuis le CSV");
    verifier(relu.emploiGroupe("Licence 1").size() == 2U, "seances relues depuis le CSV");
    relu.exporterEmploiGroupe("Licence 1", dossier + "/emploi.csv");
    verifier(std::filesystem::exists(dossier + "/emploi.csv"), "export CSV cree");

    std::cout << "\nBilan : " << reussis << " reussis, " << echoues << " echoues\n";
    return echoues == 0 ? 0 : 1;
}
