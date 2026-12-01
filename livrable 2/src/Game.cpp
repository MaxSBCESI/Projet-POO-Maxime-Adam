#include "Game.hpp"

#include <stdexcept>
#include <utility>

Game::Game(Grid grid, std::unique_ptr<Rule> rule) : grid_(std::move(grid)), rule_(std::move(rule)) {
    if (!rule_) {
        throw std::invalid_argument("Game : il faut une regle");
    }
}

// A COMPLETER : nextGeneration, checkGridAfter
