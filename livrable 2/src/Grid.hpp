#pragma once

#include <vector>

#include "Cell.hpp"
#include "Rule.hpp"

// Grille rectangulaire de cellules.
// Les cellules sont reperees par (ligne, colonne), (0, 0) est en haut a gauche.
class Grid {
public:
    // Leve std::invalid_argument si une dimension est <= 0 ou si la grille est trop grande.
    Grid(int rows, int cols);

    int rows() const { return rows_; }
    int cols() const { return cols_; }

    // Acces a une cellule. Leve std::out_of_range si (row, col) est hors de la grille.
    const Cell& cell(int row, int col) const;
    void setState(int row, int col, const EtatCellule& state);

    // Nombre de voisines vivantes parmi les 8 cellules adjacentes (les bords ne sont pas relies).
    int countAliveNeighbours(int row, int col) const;

    // Passe a l'iteration suivante avec la regle donnee.
    // Toute la nouvelle generation est calculee avant d'etre appliquee,
    // sinon les cellules deja modifiees fausseraient le calcul des suivantes.
    // Retourne vrai si au moins une cellule a change d'etat.
    bool nextGeneration(const Rule& rule);

    bool operator==(const Grid& other) const;

private:
    int rows_;
    int cols_;
    std::vector<Cell> cells_;
};
