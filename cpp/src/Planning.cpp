#include "Planning.hpp"

#include <algorithm>
#include <fstream>
#include <sstream>
#include <utility>

namespace uin::salles {
namespace {

std::vector<std::string> decouper(const std::string& ligne) {
    std::vector<std::string> champs;
    std::stringstream flux(ligne);
    std::string morceau;
    while (std::getline(flux, morceau, ';')) {
        champs.push_back(morceau);
    }
    return champs;
}

void exigerChamps(const std::vector<std::string>& champs, std::size_t nombre,
                  const std::string& ligne) {
    if (champs.size() != nombre) {
        throw std::runtime_error("Ligne CSV invalide : " + ligne);
    }
}

int entier(const std::string& texte) {
    try {
        return std::stoi(texte);
    } catch (const std::exception&) {
        throw std::runtime_error("Nombre invalide dans le CSV : " + texte);
    }
}

bool booleen(const std::string& texte) {
    return texte == "1" || texte == "oui" || texte == "true";
}

std::ifstream ouvrirLecture(const std::string& chemin) {
    std::ifstream fichier(chemin);
    if (!fichier) {
        throw std::runtime_error("Fichier introuvable : " + chemin);
    }
    return fichier;
}

std::ofstream ouvrirEcriture(const std::string& chemin) {
    std::ofstream fichier(chemin);
    if (!fichier) {
        throw std::runtime_error("Impossible d'écrire dans : " + chemin);
    }
    return fichier;
}

template <typename Predicat>
std::vector<const Seance*> filtrer(const std::vector<std::unique_ptr<Seance>>& seances,
                                   Predicat predicat) {
    std::vector<const Seance*> resultat;
    for (const auto& seance : seances) {
        if (predicat(*seance)) {
            resultat.push_back(seance.get());
        }
    }
    std::sort(resultat.begin(), resultat.end(), [](const Seance* a, const Seance* b) {
        if (a->creneau().jour() != b->creneau().jour()) {
            return static_cast<int>(a->creneau().jour()) <
                   static_cast<int>(b->creneau().jour());
        }
        return a->creneau().debut() < b->creneau().debut();
    });
    return resultat;
}

}  // namespace

void Planning::ajouterSalle(Salle salle) {
    if (chercherSalle(salle.code())) {
        throw ConflitException("Salle déjà existante : " + salle.code());
    }
    salles_.push_back(std::move(salle));
}

std::optional<Salle> Planning::chercherSalle(const std::string& code) const {
    for (const Salle& salle : salles_) {
        if (salle.code() == code) {
            return salle;
        }
    }
    return std::nullopt;
}

void Planning::planifier(std::unique_ptr<Seance> seance) {
    if (!seance) {
        throw std::invalid_argument("Séance vide");
    }
    const std::optional<Salle> salle = chercherSalle(seance->salle());
    if (!salle) {
        throw ConflitException("Salle inconnue : " + seance->salle());
    }
    if (seance->effectif() > salle->capacite()) {
        throw ConflitException("Capacité dépassée : " + std::to_string(seance->effectif()) +
                               " étudiants pour " + std::to_string(salle->capacite()) +
                               " places en " + salle->code());
    }
    if (!salle->convient(seance->effectif(), seance->equipementRequis())) {
        throw ConflitException("Équipement absent en " + salle->code() + " : " +
                               seance->equipementRequis());
    }
    for (const auto& existante : seances_) {
        if (!seance->creneau().chevauche(existante->creneau())) {
            continue;
        }
        if (seance->salle() == existante->salle()) {
            throw ConflitException("Conflit de salle : " + seance->salle() +
                                   " déjà occupée par " + existante->ue());
        }
        if (seance->enseignant() == existante->enseignant()) {
            throw ConflitException("Conflit d'enseignant : " + seance->enseignant() +
                                   " enseigne déjà " + existante->ue());
        }
        if (seance->groupe() == existante->groupe()) {
            throw ConflitException("Conflit de groupe : " + seance->groupe() +
                                   " a déjà " + existante->ue());
        }
    }
    seances_.push_back(std::move(seance));
}

std::vector<const Seance*> Planning::emploiGroupe(const std::string& groupe) const {
    return filtrer(seances_, [&groupe](const Seance& s) { return s.groupe() == groupe; });
}

std::vector<const Seance*> Planning::emploiEnseignant(const std::string& enseignant) const {
    return filtrer(seances_,
                   [&enseignant](const Seance& s) { return s.enseignant() == enseignant; });
}

std::vector<const Seance*> Planning::emploiSalle(const std::string& salle) const {
    return filtrer(seances_, [&salle](const Seance& s) { return s.salle() == salle; });
}

void Planning::chargerSalles(const std::string& chemin) {
    std::ifstream fichier = ouvrirLecture(chemin);
    std::string ligne;
    std::getline(fichier, ligne);
    while (std::getline(fichier, ligne)) {
        if (ligne.empty()) continue;
        const std::vector<std::string> champs = decouper(ligne);
        exigerChamps(champs, 5, ligne);
        ajouterSalle(Salle(champs[0], champs[1], entier(champs[2]), booleen(champs[3]),
                           entier(champs[4])));
    }
}

void Planning::chargerSeances(const std::string& chemin) {
    std::ifstream fichier = ouvrirLecture(chemin);
    std::string ligne;
    std::getline(fichier, ligne);
    while (std::getline(fichier, ligne)) {
        if (ligne.empty()) continue;
        const std::vector<std::string> champs = decouper(ligne);
        exigerChamps(champs, 9, ligne);
        planifier(creerSeance(champs[0], champs[1], champs[2], champs[3], champs[4],
                              Creneau(jourDepuisTexte(champs[5]), entier(champs[6]),
                                      entier(champs[7])),
                              entier(champs[8])));
    }
}

void Planning::sauvegarderSalles(const std::string& chemin) const {
    std::ofstream fichier = ouvrirEcriture(chemin);
    fichier << "code;batiment;capacite;videoprojecteur;postes\n";
    for (const Salle& salle : salles_) {
        fichier << salle.code() << ';' << salle.batiment() << ';' << salle.capacite() << ';'
                << (salle.videoprojecteur() ? 1 : 0) << ';' << salle.postes() << '\n';
    }
}

void Planning::sauvegarderSeances(const std::string& chemin) const {
    std::ofstream fichier = ouvrirEcriture(chemin);
    fichier << "type;ue;enseignant;groupe;salle;jour;debut;fin;effectif\n";
    for (const auto& seance : seances_) {
        fichier << seance->type() << ';' << seance->ue() << ';' << seance->enseignant() << ';'
                << seance->groupe() << ';' << seance->salle() << ';'
                << nomJour(seance->creneau().jour()) << ';' << seance->creneau().debut() << ';'
                << seance->creneau().fin() << ';' << seance->effectif() << '\n';
    }
}

void Planning::exporterEmploiGroupe(const std::string& groupe,
                                    const std::string& chemin) const {
    std::ofstream fichier = ouvrirEcriture(chemin);
    fichier << "jour;debut;fin;type;ue;enseignant;salle;effectif\n";
    for (const Seance* seance : emploiGroupe(groupe)) {
        fichier << nomJour(seance->creneau().jour()) << ';'
                << heureTexte(seance->creneau().debut()) << ';'
                << heureTexte(seance->creneau().fin()) << ';' << seance->type() << ';'
                << seance->ue() << ';' << seance->enseignant() << ';' << seance->salle() << ';'
                << seance->effectif() << '\n';
    }
}

}  // namespace uin::salles
