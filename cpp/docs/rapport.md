# Rapport - Salles et emplois du temps

Groupe : Balkissa, Nafissa et Amira
Sujet 2 : gestion des salles et des emplois du temps

## 1. Le probleme

Dans une universite, plusieurs groupes ont cours en meme temps.
Il faut eviter qu'une salle soit donnee a deux groupes,
qu'un enseignant soit a deux endroits, ou qu'un groupe ait
deux seances en meme temps. Il faut aussi verifier que la
salle est assez grande et qu'elle a l'equipement demande,
par exemple des postes informatiques pour un TP.

Notre programme en C++20 permet de gerer les salles,
de planifier des cours, des TD et des TP, et de consulter
l'emploi du temps d'un groupe, d'un enseignant ou d'une salle.
Quand une regle est cassee, la seance est refusee avec la raison.

## 2. Les classes

Creneau represente un jour avec une heure de debut et une heure
de fin, en minutes. Son invariant est que le debut est avant la fin.
Sa methode chevauche dit si deux creneaux se marchent dessus.

Salle represente une salle avec son code, son batiment, sa capacite,
son videoprojecteur et ses postes informatiques.
Sa methode convient verifie la capacite et l'equipement.

Seance est une classe abstraite : UE, enseignant, groupe, salle,
creneau et effectif. Ses filles sont Cours, TD et TP.
Le TP exige des postes informatiques, c'est le polymorphisme :
chaque type de seance dit lui-meme son equipement.

Planning garde les salles et les seances et applique les regles.
Quand une seance est interdite, il lance ConflitException,
une exception metier qui contient la raison du refus.

## 3. Les regles

- EDT-01 : les salles ont un code, un batiment, une capacite
  et des equipements.
- EDT-02 : pas deux seances dans la meme salle en meme temps.
- EDT-03 : pas deux seances pour le meme enseignant ou le meme
  groupe en meme temps.
- EDT-04 : effectif inferieur ou egal a la capacite,
  equipement demande present dans la salle.
- EDT-05 : emploi du temps par groupe, enseignant et salle.

## 4. Les donnees

Les donnees sont sauvegardees en CSV, avec le point-virgule
comme separateur. Le fichier donnees/salles.csv contient
12 salles des facultes FAST, FESA, FLSH et FSEG.
Le fichier donnees/seances.csv contient 16 seances,
dont l'emploi du temps de Licence 1 du lundi au vendredi.
Les heures y sont en minutes : 480 pour 8h00, 600 pour 10h00.

Au demarrage, le programme charge ces deux fichiers.
L'option Sauvegarder du menu les reecrit.
L'option Exporter ecrit l'emploi d'un groupe dans un CSV.

## 5. Le menu

Le programme principal est un menu texte :
lister les salles, ajouter une salle, planifier une seance,
afficher l'emploi d'un groupe, d'un enseignant ou d'une salle,
exporter en CSV, sauvegarder, quitter.
Si une seance est refusee, le menu affiche Refuse avec la raison
et le programme continue, il ne plante pas.

## 6. La verification

Le programme tests/verification.cpp contient 18 cas :
chevauchement, creneau invalide, capacite, conflits de salle,
d'enseignant et de groupe, TP sans postes, salle inconnue,
et aller-retour CSV. Resultat obtenu :
Bilan : 18 reussis, 0 echoues.

## 7. Limites et ameliorations

Le programme gere une semaine type, sans les dates ni les
jours feries. Les noms doivent etre ecrits exactement pareil
pour etre reconnus. On pourrait ajouter la recherche d'une
salle libre a un creneau donne, la modification d'une seance
et une interface graphique.

## 8. La maquette web

Nous avons aussi realise un site web de presentation :
page d'accueil, page des salles avec recherche et filtres
par faculte, et page de l'emploi du temps de Licence 1.
Ce site montre a quoi ressemblerait l'application pour les
etudiants. Le coeur du projet, les regles et les refus,
est dans le programme C++.

## Conclusion

Le projet repond aux exigences EDT-01 a EDT-05 :
les salles et leurs equipements, le refus des conflits,
le controle de la capacite et de l'equipement, et la
consultation des emplois du temps. La verification
automatique prouve que les regles fonctionnent.
