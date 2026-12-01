#pragma once

#include "EtatCellule.hpp"

// Une cellule de la grille : elle connait seulement son etat.
class Cell {
public:
    Cell() : state_(&Dead::instance()) {}

    const EtatCellule& state() const { return *state_; }
    void setState(const EtatCellule& state) { state_ = &state; }

    bool isAlive() const { return state_->isAlive(); }

private:
    const EtatCellule* state_;
};
