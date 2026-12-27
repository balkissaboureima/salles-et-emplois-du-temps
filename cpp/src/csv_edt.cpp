#include "uincampus/csv_edt.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <vector>
namespace uin {
namespace {
std::vector<std::string> decouper(const std::string& ligne, char sep) {
    std::vector<std::string> morceaux;
    std::stringstream flux(ligne);
    std::string morceau;
    while (std::getline(flux, morceau, sep)) morceaux.push_back(morceau);
    return morceaux;
}
} // namespace
void sauvegarder_csv(const EmploiDuTemps& edt, const std::string& fs, const std::string& fe) {
    std::ofstream salles(fs);
    if (!salles) throw std::runtime_error("Impossible d'ecrire " + fs);
    salles << "code;batiment;capacite;equipements\n";
    for (const auto& salle : edt.salles()) {
        salles << salle.code() << ';' << salle.batiment() << ';' << salle.capacite() << ';';
        bool premier = true;
        for (const auto& eq : salle.equipements()) {
            if (!premier) salles << '|';
            salles << eq;
            premier = false;
        }
        salles << '\n';
    }
    std::ofstream seances(fe);
    if (!seances) throw std::runtime_error("Impossible d'ecrire " + fe);
    seances << "ue;enseignant;groupe;effectif;salle;jour;debut;fin;equipement\n";
    for (const auto& seance : edt.seances()) {
        seances << seance.code_ue() << ';' << seance.enseignant() << ';' << seance.groupe() << ';'
                << seance.effectif() << ';' << seance.code_salle() << ';' << seance.creneau().jour() << ';'
                << seance.creneau().debut_minutes() << ';' << seance.creneau().fin_minutes() << ';'
                << seance.equipement_requis() << '\n';
    }
}
EmploiDuTemps charger_csv(const std::string& fs, const std::string& fe) {
    EmploiDuTemps edt;
    std::ifstream salles(fs);
    if (!salles) throw std::runtime_error("Impossible de lire " + fs);
    std::string ligne;
    std::getline(salles, ligne);
    while (std::getline(salles, ligne)) {
        if (ligne.empty()) continue;
        auto champs = decouper(ligne, ';');
        std::vector<std::string> equipements;
        if (champs.size() > 3 && !champs[3].empty()) equipements = decouper(champs[3], '|');
        edt.ajouter_salle(Salle(champs[0], champs[1], std::stoi(champs[2]), equipements));
    }
    std::ifstream seances(fe);
    if (!seances) throw std::runtime_error("Impossible de lire " + fe);
    std::getline(seances, ligne);
    while (std::getline(seances, ligne)) {
        if (ligne.empty()) continue;
        auto champs = decouper(ligne, ';');
        std::string eq = champs.size() > 8 ? champs[8] : "";
        edt.ajouter_seance(Seance(champs[0], champs[1], champs[2], std::stoi(champs[3]), champs[4],
                                  Creneau(champs[5], std::stoi(champs[6]), std::stoi(champs[7])), eq));
    }
    return edt;
}
} // namespace uin
