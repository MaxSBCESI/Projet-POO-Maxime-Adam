#pragma once

#include <memory>

#include "Grid.hpp"
#include "Rule.hpp"

// Le jeu : une grille, une regle et le numero de l'iteration.
// Cette classe ne sait rien de l'affichage (console ou graphique).
class Game {
public:
    // Leve std::invalid_argument si la regle est absente.
    Game(Grid grid, std::unique_ptr<Rule> rule);

    // Calcule l'iteration suivante.
    // Retourne faux (et le jeu devient "stable") si plus aucune cellule ne change.
    bool nextGeneration();

    // Test unitaire : verifie l'etat de la grille apres un nombre arbitraire d'iterations.
    // Parametres : la grille attendue et le nombre d'iterations.
    // Le jeu n'est pas modifie (le calcul se fait sur une copie de la grille).
    // Retourne vrai si la grille obtenue est identique a la grille attendue.
    bool checkGridAfter(const Grid& expected, int iterations) const;

    const Grid& grid() const { return grid_; }
    int iteration() const { return iteration_; }
    bool isStable() const { return stable_; }

private:
    Grid grid_;
    std::unique_ptr<Rule> rule_;
    int iteration_ = 0;
    bool stable_ = false;
};
