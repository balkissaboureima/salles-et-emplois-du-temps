#include <iostream>

#include "Creneau.hpp"
#include "EmploiDuTemps.hpp"
#include "Groupe.hpp"
#include "Matiere.hpp"
#include "Seance.hpp"

int main() {
    Groupe fastL2("FAST", Niveau::Licence2, 80);

    Matiere algo("Algorithmique", "INF201", TypeMatiere::Cours);
    Matiere maths("Mathematiques", "MAT201", TypeMatiere::Cours);
    Matiere prog("Programmation", "INF202", TypeMatiere::TP);

    Seance s1(fastL2, algo, Creneau(Jour::Lundi, 8, 10));
    Seance s2(fastL2, maths, Creneau(Jour::Lundi, 10, 12));
    Seance s3(fastL2, prog, Creneau(Jour::Lundi, 9, 11));

    EmploiDuTemps emploi;

    std::cout << "Ajout seance 1 : " << emploi.ajouter(s1) << '\n';
    std::cout << "Ajout seance 2 : " << emploi.ajouter(s2) << '\n';
    std::cout << "Ajout seance 3 : " << emploi.ajouter(s3) << '\n';

    std::cout << "\nEmploi du temps :\n";
    std::cout << emploi;
    std::cout << "Nombre de seances : " << emploi.seances().size() << '\n';

    return 0;
}