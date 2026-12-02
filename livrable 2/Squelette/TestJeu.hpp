#pragma once
#include "Jeu.hpp"

class TestJeu {
public:
    bool testerGeneration(const Grille& initiale, const Grille& attendue, int iterations) const;
    bool testerGenerationConway() const;
    bool testerTopologieTorique() const;
    bool testerObstacles() const;
    bool testerMotifs() const;
};
