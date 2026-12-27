
## Relations entre classes

- Seance contient un Creneau : la composition.
- Planning contient plusieurs Salle et plusieurs Seance.
- Les seances sont gardees avec unique_ptr, donc le Planning
  est leur seul proprietaire et la memoire est liberee seule.
- Cours, TD et TP heritent de Seance : l'heritage.
- ConflitException herite de std::runtime_error.

## Diagramme de classes

```mermaid
classDiagram
    Seance <|-- Cours
    Seance <|-- TD
    Seance <|-- TP
    Seance *-- Creneau
    Planning o-- Salle
    Planning o-- Seance
    Planning ..> ConflitException

    class Creneau {
        jour
        debut
        fin
        chevauche()
    }
    class Salle {
        code
        batiment
        capacite
        videoprojecteur
        postes
        convient()
    }
    class Seance {
        ue
        enseignant
        groupe
        salle
        effectif
        type()
    }
    class Planning {
        ajouterSalle()
        planifier()
        emploiDuTempsGroupe()
        emploiDuTempsEnseignant()
        emploiDuTempsSalle()
    }

## Lien avec le socle UIN-Campus

Le module salles et emplois du temps est branche au socle
UIN-Campus dans la bibliotheque uin_module, avec les classes
du socle comme Etudiant, UE et Note. Le programme uin-campus
est la version integree au socle. Le programme uin-salles est
le module autonome, avec le menu complet et la verification
de 18 cas.
