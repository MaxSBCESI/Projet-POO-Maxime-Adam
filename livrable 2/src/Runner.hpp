#pragma once

#include "Game.hpp"

// Mode de fonctionnement du programme (console ou graphique).
// main() n'utilise que cette interface : la logique du jeu est separee de l'affichage.
class Runner {
public:
    virtual ~Runner() = default;
    virtual void run(Game& game) = 0;
};
