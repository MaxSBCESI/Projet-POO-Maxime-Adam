#pragma once
#include "Cellule.hpp"
// Definit les regles de changement d'etat.
class Regle {
    public:
    // Detruit la regle.
    virtual ~Regle() = default;
    // Calcule le prochain etat d'une cellule.
    virtual EtatCellule* calculerProchainEtat(const Cellule& cellule, int voisinsVivants) const = 0;
};

// Definit les regles de changement d'etat.
class RegleDeLaVie final : public Regle {
    public:
    // Calcule l'etat selon les regles de Conway.
    EtatCellule* calculerProchainEtat(const Cellule& cellule, int voisinsVivants) const override;
};
