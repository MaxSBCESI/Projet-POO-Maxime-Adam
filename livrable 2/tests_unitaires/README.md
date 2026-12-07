# Tests du projet — Jeu de la vie

Ce projet contient deux ensembles complémentaires de tests :

1. `tests/` : tests du jeu et tests paramétrés des générations, notamment l'exigence du sujet qui demande de vérifier une grille attendue après un nombre donné d'itérations.
2. `tests_unitaires/` : tests ciblés des classes et fonctionnalités, sans framework externe.

## Test paramétré exigé par le sujet

La fonction est définie dans `tests/TestJeu.cpp` :

```cpp
bool TestJeu::testerGeneration(
    const Grille& initiale,
    const Grille& attendue,
    int iterations
);
```

Elle reçoit la grille de départ, la grille attendue et le nombre d'itérations. Elle lance le jeu avec une vue muette, puis compare la grille finale à la grille attendue avec `estIdentique()`.

Elle est utilisée dans `TestJeu::testerGenerations()` pour vérifier notamment :

- le clignotant après 1 et 2 itérations ;
- la détection d'un résultat incorrect ;
- zéro itération ;
- un bloc stable après plusieurs itérations ;
- une cellule isolée ;
- le déplacement d'un planeur.

Des tests complémentaires couvrent également la topologie torique et les obstacles dans les autres fonctions de `TestJeu.cpp`.

## Couverture des tests unitaires

- `TestsCelluleRegle.cpp` : construction des cellules vivantes et mortes, conservation de l'état d'un obstacle, naissance avec 3 voisins et survie selon le nombre de voisins (0 à 8).
- `TestsTopologieGrille.cpp` : voisinages classique et torique, oscillateur clignotant et influence des bords opposés en topologie torique.
- `TestsFichiersMotifs.cpp` : lecture d'une matrice valide avec obstacles, placement d'un motif (bords rognés, obstacle préservé).

Les cas de lecture invalide, d'écriture et d'aller-retour sont également couverts par `tests/TestJeu.cpp`, notamment avec `testerLecture()`.

## Prérequis

- Un compilateur C++ compatible avec C++17.
- CMake 3.16 ou une version ultérieure.
- SFML 2.6.2, nécessaire à la version graphique du projet.

SFML doit être installée et accessible à CMake. Si elle est installée dans un emplacement non standard, il peut être nécessaire de préciser son chemin avec `CMAKE_PREFIX_PATH`.

## Compilation et exécution

Depuis la racine de `livrable 2` :

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

Pour lancer uniquement les tests unitaires :

```bash
./build/tests_unitaires_bin
```

Pour lancer les tests du jeu, dont le test paramétré des générations :

```bash
./build/tests_integration_bin
```

CTest exécute les deux suites séparément :

- `tests_unitaires` : tests unitaires ;
- `tests_integration` : tests d'intégration et tests du jeu.
