#pragma once

#include <string>
#include <vector>

#include "Position.hpp"

// Définit le calcul des voisins et fournit les topologies disponibles.
class Topologie {
public:
    virtual ~Topologie() = default;
    virtual std::vector<Position> calculerVoisins(Position position, int lignes, int colonnes) const = 0;
    virtual std::string nom() const = 0;
    virtual Topologie* cloner() const = 0;

    static const Topologie& classique();
    static const Topologie& torique();
};

class TopologieClassique final : public Topologie {
public:
    std::vector<Position> calculerVoisins(Position position, int lignes, int colonnes) const override;
    std::string nom() const override { return "classique"; }
    Topologie* cloner() const override { return new TopologieClassique(*this); }
};

class TopologieTorique final : public Topologie {
public:
    std::vector<Position> calculerVoisins(Position position, int lignes, int colonnes) const override;
    std::string nom() const override { return "torique"; }
    Topologie* cloner() const override { return new TopologieTorique(*this); }

private:
    void ajouterVoisinUnique(std::vector<Position>& voisins, Position centre,
                             int deltaLigne, int deltaColonne,
                             int lignes, int colonnes) const;
};
