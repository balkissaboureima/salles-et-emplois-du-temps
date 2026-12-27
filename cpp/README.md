# Salles et emplois du temps

Projet C++20 de gestion des salles et des emplois du temps.
Groupe : Balkissa, Nafissa et Amira.

Le programme refuse les conflits de salle, d'enseignant et de groupe,
les capacites depassees et les equipements absents.
Les donnees sont dans donnees/salles.csv et donnees/seances.csv.

## Compiler

    cmake -S . -B build
    cmake --build build

## Lancer le menu

    ./build/uin-salles

## Verifier

    ./build/uincampus_salles_verification

Resultat attendu : Bilan : 18 reussis, 0 echoues

## Organisation

- include/ : les classes Creneau, Salle, Seance, Planning
- src/ : les regles du Planning et les fichiers CSV
- app/ : le menu texte
- tests/ : le programme de verification
- donnees/ : les salles et les seances en CSV
- docs/ : la conception et le rapport

## Documentation

- docs/conception.md : les classes et leurs relations
- docs/rapport.md : le rapport complet
- docs/demo.md : le script de demonstration
- docs/questions.md : questions et reponses de presentation
- JOURNAL.md : le journal de bord
- CHANGELOG.md : l'historique des versions
