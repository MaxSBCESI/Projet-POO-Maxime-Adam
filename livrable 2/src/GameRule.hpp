#pragma once

#include "Rule.hpp"

// Regles de Conway :
//  - une cellule morte avec exactement 3 voisines vivantes devient vivante ;
//  - une cellule vivante avec 2 ou 3 voisines vivantes reste vivante, sinon elle meurt.
class GameRule : public Rule {
public:
    const EtatCellule& nextState(const Cell& cell, int aliveNeighbours) const override;
};
