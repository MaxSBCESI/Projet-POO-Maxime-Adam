# Projet POO – Jeu de la vie

Projet réalisé dans le cadre du cours de Programmation Orientée Objet (POO).

Ce dépôt contient les deux livrables du projet consacré à l'implémentation du Jeu de la vie de Conway en C++.

## Organisation du dépôt

- `livrable 1/` : documents et diagrammes de conception du projet.
- `livrable 2/` : implémentation C++ du Jeu de la vie, interfaces, fonctionnalités et tests.

## Livrable 2 – Compilation

### Prérequis

- Un compilateur C++ compatible C++17
- CMake 3.16 ou supérieur
- SFML 2.6.2

### Compilation

Depuis le dossier `livrable 2` :

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel 4

#Exécution
#Exemple en mode console :
./build/game-of-life grille_test.txt --mode=console --iterations=5

#Tests
#Pour exécuter les tests :
ctest --test-dir build --output-on-failure

#Tests
#Pour exécuter les tests :
ctest --test-dir build --output-on-failure
