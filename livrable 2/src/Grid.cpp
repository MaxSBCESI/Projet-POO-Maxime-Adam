#include "Grid.hpp"

#include <stdexcept>

namespace {
const long long kMaxCells = 20000000;
}

Grid::Grid(int rows, int cols) : rows_(rows), cols_(cols) {
    if (rows <= 0 || cols <= 0) {
        throw std::invalid_argument("Les dimensions de la grille doivent etre strictement positives");
    }
    if (static_cast<long long>(rows) * cols > kMaxCells) {
        throw std::invalid_argument("Grille trop grande");
    }
    cells_.resize(static_cast<size_t>(rows) * cols);
}

// A COMPLETER : cell, setState, countAliveNeighbours, nextGeneration, operator==
