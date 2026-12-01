#pragma once

#include "Cell.hpp"

// Classe de base des regles du jeu.
// Elle est independante des etats des cellules : pour changer les regles,
// il suffit d'ecrire une nouvelle classe fille, sans modifier Grid ni Game.
class Rule {
public:
    virtual ~Rule() = default;

    // Donne l'etat de la cellule a l'iteration suivante
    // a partir de son etat actuel et du nombre de voisines vivantes.
    virtual const EtatCellule& nextState(const Cell& cell, int aliveNeighbours) const = 0;
};
