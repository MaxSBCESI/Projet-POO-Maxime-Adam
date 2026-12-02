#pragma once
#include <memory>
class EtatCellule {
public:
    virtual ~EtatCellule() = default;
    virtual bool estVivante() const = 0;
    virtual std::unique_ptr<EtatCellule> cloner() const = 0;
    virtual int convertirEnEntier() const = 0;
};
class EstVivante final : public EtatCellule {
public:
    bool estVivante() const override { return true; }
    std::unique_ptr<EtatCellule> cloner() const override;
    int convertirEnEntier() const override { return 1; }
};
class EstMorte final : public EtatCellule {
public:
    bool estVivante() const override { return false; }
    std::unique_ptr<EtatCellule> cloner() const override;
    int convertirEnEntier() const override { return 0; }
};
