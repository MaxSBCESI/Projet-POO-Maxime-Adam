#pragma once

#include <string>
#include <vector>

#include "Position.hpp"

// Construction pré-programmée : liste de cellules vivantes relatives à une origine.
class Motif {
public:
    Motif(const std::string& nom, const std::vector<Position>& cellules)
        : nom(nom), cellules(cellules) {}

    const std::string& getNom() const { return nom; }
    const std::vector<Position>& getCellules() const { return cellules; }

private:
    std::string nom;
    std::vector<Position> cellules;
};