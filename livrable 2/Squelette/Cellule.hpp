#pragma once
#include "EtatCellule.hpp"
#include <memory>
class Cellule {
public:
    explicit Cellule(bool vivante=false);
    explicit Cellule(std::unique_ptr<EtatCellule> etatInitial);
    virtual ~Cellule() = default;
    Cellule(const Cellule& autre);
    Cellule& operator=(const Cellule& autre);
    virtual bool estVivante() const;
    virtual bool estObstacle() const { return false; }
    const EtatCellule& getEtat() const;
    virtual void setEtat(std::unique_ptr<EtatCellule> nouvelEtat);
    virtual std::unique_ptr<Cellule> clonerCellule() const;
protected:
    std::unique_ptr<EtatCellule> etat_;
};
class CelluleObstacle final : public Cellule {
public:
    explicit CelluleObstacle(bool vivante=false) : Cellule(vivante) {}
    bool estObstacle() const override { return true; }
    void setEtat(std::unique_ptr<EtatCellule> nouvelEtat) override;
    std::unique_ptr<Cellule> clonerCellule() const override;
};
