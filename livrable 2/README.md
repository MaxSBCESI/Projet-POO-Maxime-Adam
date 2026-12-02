# Squelette corrigé — Jeu de la vie

Ce dossier reprend les noms de classes, attributs, méthodes et relations du diagramme UML. Les méthodes sont volontairement laissées sous forme de squelettes ou de valeurs provisoires : il s'agit d'une base de travail à compléter, pas d'une application fonctionnelle.

## Compilation de vérification

Depuis `Squelette_corrige/src` :

```bash
make clean
make
```

La compilation vérifie les signatures et les dépendances entre classes. Les tests fonctionnels ne sont pas encore implémentés dans cette version.

## Ordre conseillé pour compléter

1. `EtatCellule.cpp` et `Cellule.cpp` : états polymorphes, clonage et obstacles immuables.
2. `Topologie.cpp` : voisinage classique et torique.
3. `Regle.cpp` : règles de Conway.
4. `Grille.cpp` : calcul simultané des générations et placement des motifs.
5. `LecteurFichier.cpp` et `EcrivainFichier.cpp` : import/export robuste.
6. `BibliothequeMotifs.cpp` et `ControleurClavier.cpp` : motifs et demandes utilisateur.
7. `VueConsole.cpp` et `VueSFML.cpp` : affichage et événements.
8. `Jeu.cpp` et `LancerJeu.cpp` : orchestration et lancement.
9. `TestJeu.cpp` et `tests.cpp` : tests de générations et extensions.

Le code complet correspondant se trouve dans le dossier voisin `Code_complet`.
