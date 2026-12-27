
## Relations entre classes

- Seance contient un Creneau : la composition.
- Planning contient plusieurs Salle et plusieurs Seance.
- Les seances sont gardees avec unique_ptr, donc le Planning
  est leur seul proprietaire et la memoire est liberee seule.
- Cours, TD et TP heritent de Seance : l'heritage.
- ConflitException herite de std::runtime_error.
