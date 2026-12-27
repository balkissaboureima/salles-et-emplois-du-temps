# Script de demonstration

1. Compiler : cmake -S . -B build puis cmake --build build
2. Verifier : ./build/uincampus_salles_verification
   Resultat attendu : Bilan : 18 reussis, 0 echoues
3. Lancer le menu : ./build/uin-salles
4. Choix 4, groupe Licence 1 : emploi du temps affiche
5. Choix 3, TD Maths, Dr X, Licence 2, salle A101,
   lundi 9h a 11h, effectif 30 :
   le programme refuse, conflit de salle avec Algorithmique
6. Choix 7 : exporter l'emploi de Licence 1 en CSV
7. Choix 0 : quitter
