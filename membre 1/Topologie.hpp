#pragma once
#include "Position.hpp"
#include <vector>
// Definit le calcul des voisins.
class Topologie {
    public:
    // Detruit la topologie.
    virtual ~Topologie() = default;
    // Calcule les voisins d'une position.
    virtual std::vector<Position> calculerVoisins(Position position, int lignes, int colonnes) const = 0;
};

// Definit le calcul des voisins.
class TopologieClassique final : public Topologie {
    public:
    // Calcule les voisins sans depasser les bords.
    // Calcule les voisins en reliant les bords.
    std::vector<Position> calculerVoisins(Position position, int lignes, int colonnes) const override;
};

// Definit le calcul des voisins.
class TopologieTorique final : public Topologie {
    public:
    // Calcule les voisins selon cette topologie.
    std::vector<Position> calculerVoisins(Position position, int lignes, int colonnes) const override;
    private:
    // Ajoute un voisin sans doublon.
    void ajouterVoisinUnique(std::vector<Position>& voisins, Position centre,
    int deltaLigne, int deltaColonne,
    int lignes, int colonnes) const;
};
