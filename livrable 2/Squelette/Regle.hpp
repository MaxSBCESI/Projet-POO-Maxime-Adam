#pragma once
#include "Cellule.hpp"
#include <memory>
class Regle {
public:
    virtual ~Regle() = default;
    virtual std::unique_ptr<EtatCellule> calculerProchainEtat(const Cellule& cellule, int voisinsVivants) const = 0;
};
class RegleDeLaVie final : public Regle {
public:
    std::unique_ptr<EtatCellule> calculerProchainEtat(const Cellule& cellule, int voisinsVivants) const override;
};
