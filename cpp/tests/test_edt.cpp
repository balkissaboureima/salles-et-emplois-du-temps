#include <cassert>
#include <iostream>

#include "uincampus/creneau.hpp"
#include "uincampus/emploi_du_temps.hpp"
#include "uincampus/salle.hpp"
#include "uincampus/seance.hpp"

using namespace uin;

int main() {
    // Test 1: chevauchement de creneaux
    assert(Creneau("Lundi", 480, 600).chevauche(Creneau("Lundi", 540, 660)));
    assert(!Creneau("Lundi", 480, 600).chevauche(Creneau("Lundi", 600, 720)));
    assert(!Creneau("Lundi", 480, 600).chevauche(Creneau("Mardi", 480, 600)));
    std::cout << "Test 1 OK: chevauchement\n";

    EmploiDuTemps edt;
    edt.ajouter_salle(Salle("A101", "Batiment A", 60, {"videoprojecteur"}));
    edt.ajouter_salle(Salle("TP1", "Batiment B", 30, {"ordinateurs"}));

    // Test 2: seance normale acceptee
    edt.ajouter_seance(Seance("INF101", "M. Diallo", "L2 Info G1", 45, "A101",
                              Creneau("Lundi", 480, 600), "videoprojecteur"));
    assert(edt.seances().size() == 1);
    std::cout << "Test 2 OK: seance acceptee\n";

    // Test 3: conflit de salle refuse
    bool refuse = false;
    try {
        edt.ajouter_seance(Seance("INF103", "Mme Ndiaye", "L2 Info G2", 40, "A101",
                                  Creneau("Lundi", 540, 660)));
    } catch (const ConflitException&) { refuse = true; }
    assert(refuse);
    std::cout << "Test 3 OK: conflit de salle refuse\n";

    // Test 4: conflit enseignant refuse
    refuse = false;
    try {
        edt.ajouter_seance(Seance("INF104", "M. Diallo", "L2 Info G2", 20, "TP1",
                                  Creneau("Lundi", 540, 660), "ordinateurs"));
    } catch (const ConflitException&) { refuse = true; }
    assert(refuse);
    std::cout << "Test 4 OK: conflit enseignant refuse\n";

    // Test 5: capacite et equipement refuses
    refuse = false;
    try {
        edt.ajouter_seance(Seance("INF105", "Mme Sow", "L2 Info G1", 80, "TP1",
                                  Creneau("Mardi", 480, 600), "ordinateurs"));
    } catch (const ConflitException&) { refuse = true; }
    assert(refuse);
    refuse = false;
    try {
        edt.ajouter_seance(Seance("INF106", "Mme Sow", "L2 Info G1", 20, "A101",
                                  Creneau("Mardi", 480, 600), "ordinateurs"));
    } catch (const ConflitException&) { refuse = true; }
    assert(refuse);
    std::cout << "Test 5 OK: capacite et equipement refuses\n";

    std::cout << "Tous les tests passent\n";
    return 0;
}
