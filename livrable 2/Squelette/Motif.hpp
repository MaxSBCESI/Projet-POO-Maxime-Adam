#pragma once
#include "Position.hpp"
#include <vector>
#include <string>
class Motif {
public:
    Motif() = default;
    explicit Motif(std::vector<Position> cellules) : cellules_(std::move(cellules)) {}
    const std::vector<Position>& getCellules() const { return cellules_; }
private:
    std::vector<Position> cellules_;
};
