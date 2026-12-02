#pragma once
#include "Position.hpp"
#include <vector>
class Topologie {
public:
    virtual ~Topologie() = default;
    virtual std::vector<Position> calculerVoisins(Position position, int lignes, int colonnes) const = 0;
};
class TopologieClassique final : public Topologie {
public:
    std::vector<Position> calculerVoisins(Position position, int lignes, int colonnes) const override;
};
class TopologieTorique final : public Topologie {
public:
    std::vector<Position> calculerVoisins(Position position, int lignes, int colonnes) const override;
};
