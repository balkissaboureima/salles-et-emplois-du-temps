# Salles et Emplois du Temps

## Projet C++ : salles et emplois du temps

Ce depot contient le Sujet 2 du projet integrateur
de POO en C++20 : un module salles et emplois du
temps ajoute au socle UIN-Campus.

Il y a deux programmes qui se completent :

- uin-campus : la version integree au socle
  UIN-Campus, dans la bibliotheque uin_module.
- uin-salles : le module autonome, avec le menu
  complet, ajouter une salle, planifier une seance,
  et la verification de 18 cas.

Le site HTML et CSS a la racine est la maquette
visuelle du projet : page d'accueil, page des
salles et page des emplois du temps.

## Compiler

Depuis la racine du depot :

    cmake -S cpp -B build
    cmake --build build

## Lancer

Version integree au socle, depuis la racine :

    ./build/uin-campus

Module autonome, depuis le dossier cpp :

    cd cpp
    ../build/uin-salles

## Verifier

    ./build/test_edt
    cd cpp
    ../build/uincampus_salles_verification

Resultat attendu : 5 tests OK, puis bilan
18 reussis, 0 echoues.

## Documentation

- Conception et diagramme de classes :
  cpp/docs/conception.md
- Rapport : cpp/docs/rapport.md
