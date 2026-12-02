#pragma once
#include "Cellule.hpp"
#include "Topologie.hpp"
#include "Motif.hpp"
#include "Position.hpp"
#include "Regle.hpp"
#include <memory>
#include <vector>
class Grille {
public:
    Grille(int lignes, int colonnes, std::unique_ptr<Topologie> topologie);
    Grille(const Grille& autre);
    Grille& operator=(const Grille& autre);
    Grille(Grille&& autre) noexcept = default;
    Grille& operator=(Grille&& autre) noexcept = default;
    void definirObstacle(int ligne, int colonne, bool vivante);
    int getLignes() const { return lignes_; }
    int getColonnes() const { return colonnes_; }
    const Cellule& getCellule(int ligne, int colonne) const;
    Cellule& getCellule(int ligne, int colonne);
    int compterVoisinsVivants(int ligne, int colonne) const;
    bool mettreAJour(const Regle& regle);
    bool estIdentique(const Grille& autre) const;
    void placerMotif(const Motif& motif, Position origine);
    void definirTopologie(std::unique_ptr<Topologie> topologie);
private:
    void verifierCoordonnees(int ligne, int colonne) const;
    int lignes_, colonnes_;
    std::vector<std::vector<std::unique_ptr<Cellule>>> cellules_;
    std::unique_ptr<Topologie> topologie_;
};
