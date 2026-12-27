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

## Annexe A : correspondance avec le cahier des charges

Le sujet demande un module C++ ajoute au socle UIN-Campus.
Notre projet contient deux programmes qui se completent.
Le programme uin-campus est la version integree au socle,
dans la bibliotheque uin_module, avec les classes du socle
comme Etudiant, UE et Note. Le programme uin-salles est le
module autonome, avec le menu complet et la verification
de 18 cas. Les deux compilent avec CMake en C++20.

Pour EDT-01, chaque salle possede un code, un batiment,
une capacite et des equipements, videoprojecteur et postes
informatiques. Le menu permet de lister les salles et
d'ajouter une nouvelle salle. Pour EDT-02, planifier une
seance demande le type, Cours, TD ou TP, l'UE, l'enseignant,
le groupe, la salle, le jour, l'heure de debut, l'heure de
fin et l'effectif. Pour EDT-03, le programme refuse les
conflits de salle, d'enseignant et de groupe. Pour EDT-04,
il refuse aussi un effectif superieur a la capacite et un
TP sans postes informatiques. Pour EDT-05, l'emploi du
temps peut etre affiche par groupe, par enseignant et par
salle. Les donnees sont lues et sauvegardees en CSV.

## Annexe B : demonstration et verification

La demonstration commence par le programme uin-campus,
lie au socle. Au demarrage, un conflit volontaire est
essaye dans la salle A101 le lundi de 8h00 a 10h00.
Le programme refuse, car la salle est deja occupee.
Le menu permet ensuite d'afficher les salles, l'emploi
du temps du groupe L2 Info G1, celui de l'enseignant
M. Diallo et l'occupation de la salle A101. Chaque
affichage montre le jour, l'horaire, la salle, l'UE,
le groupe, l'effectif et l'enseignant.

La demonstration continue avec le programme uin-salles.
On ajoute une salle TEST1 de 40 places avec un
videoprojecteur. On planifie un cours TEST101 le samedi
de 8h00 a 10h00 pour 30 etudiants : la seance est
acceptee. On essaye ensuite un cours TEST102 le samedi
de 9h00 a 11h00 dans la meme salle : la seance est
refusee, car les deux creneaux se chevauchent. C'est
le cas d'erreur demande dans le cahier des charges.

La verification automatique contient deux programmes.
Le premier, test_edt, contient 5 cas : chevauchement,
seance acceptee, conflit de salle, conflit d'enseignant,
capacite et equipement. Le deuxieme contient 18 cas et
donne le bilan 18 reussis, 0 echoues. Il verifie aussi
le conflit de groupe, les seances qui se touchent sans
se chevaucher, la lecture des fichiers CSV et l'export.

## Annexe C : classes, invariants et limites

La classe Creneau contient un jour, une heure de debut
et une heure de fin. Son invariant est que le debut est
avant la fin. Sa fonction chevauche compare deux
creneaux du meme jour. Deux seances qui se touchent,
par exemple 8h00-10h00 puis 10h00-12h00, ne se
chevauchent pas. La classe Salle contient un code, un
batiment, une capacite toujours positive, un
videoprojecteur et un nombre de postes informatiques.
Sa fonction convient verifie que l'effectif rentre dans
la salle et que l'equipement demande est present.

La classe Seance est la classe mere. Elle contient
l'UE, l'enseignant, le groupe, la salle, le creneau et
l'effectif. Ses filles Cours, TD et TP heritent de
Seance et donnent chacune leur type. C'est l'heritage
demande dans le niveau de base. La classe Planning
contient les salles et les seances. Les seances sont
gardees avec unique_ptr, ce qui permet de melanger des
Cours, des TD et des TP dans la meme liste. Quand une
regle est cassee, Planning lance une ConflitException,
qui herite de std::runtime_error. Le menu rattrape
l'exception et affiche le message de refus sans planter.

Les limites du projet sont les suivantes. Le menu ne
permet pas encore de modifier ou de supprimer une
seance deja planifiee. Il n'y a pas d'interface
graphique, seulement un menu texte, comme demande au
niveau de base. L'export CSV de uin-campus utilise un
chemin relatif, donc le programme doit etre lance
depuis la racine du projet. Ces limites sont des
ameliorations possibles, mais elles ne changent pas
les regles principales du cahier des charges.

## Annexe D : maquette web et organisation du depot

Le depot contient aussi une maquette web en HTML et
CSS, avec trois pages : la page d'accueil, la page des
salles et la page des emplois du temps. Cette maquette
sert a visualiser le projet, avec les salles, les
facultes et les emplois du temps par niveau. Elle ne
remplace pas le programme C++ demande dans le cahier
des charges. Le programme C++ est le moteur qui
applique les regles, et le site est la vitrine qui
montre le resultat a l'utilisateur.

L'organisation du depot est la suivante. A la racine,
on trouve les pages du site et le fichier style.css.
Dans le dossier cpp, on trouve le code source, les
fichiers d'en-tete, les programmes principaux, les
tests, les donnees CSV et la documentation. Le dossier
docs contient la conception, avec le diagramme de
classes, et le present rapport. Les donnees du module
autonome sont dans donnees, et celles de la version
integree au socle sont dans data.

Pour compiler, on utilise CMake en C++20. On cree le
dossier de construction, puis on lance la compilation.
On obtient les programmes uin-campus et uin-salles,
ainsi que les programmes de verification. En conclusion,
le projet respecte le niveau de base demande : des
classes, de l'heritage, une exception, des fichiers
CSV, un menu texte, le refus des conflits et une
verification automatique. Le module est branche au
socle UIN-Campus, et la maquette web montre le projet
de maniere visuelle.


## Déclaration d'assistance

Conformément à la section 12 du cahier des charges, nous déclarons
l'usage d'un outil d'assistance conversationnel, Meta AI, pour : l'aide
à la fusion Git des deux modules C++, l'audit de conformité au cahier
des charges, la relecture de la documentation et la préparation des
questions de soutenance. Le code a été relu, compilé et testé par les
membres du groupe, qui en assument le contenu et peuvent l'expliquer.
