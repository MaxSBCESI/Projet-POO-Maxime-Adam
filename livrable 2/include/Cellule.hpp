#pragma once
#include "EtatCellule.hpp"
// Represente une cellule et son etat.
class Cellule {
    public:
    // Cree une cellule selon son etat initial.
    explicit Cellule(bool vivante=false);
    // Cree une cellule avec un etat donne.
    explicit Cellule(EtatCellule* etatInitial);
    // Libere l'etat de la cellule.
    virtual ~Cellule();
    // Copie une cellule.
    Cellule(const Cellule& autre);
    // Affecte une copie de cellule.
    Cellule& operator=(const Cellule& autre);
    // Indique si la cellule est vivante.
    virtual bool estVivante() const;
    // Indique si la cellule est un obstacle.
    virtual bool estObstacle() const {
        return false;
    }

    // Retourne l'etat actuel.
    const EtatCellule& getEtat() const;
    // Modifie l'etat de la cellule.
    virtual void setEtat(EtatCellule* nouvelEtat);
    // Cree une copie polymorphique.
    virtual Cellule* clonerCellule() const;
    protected:
    EtatCellule* etat_;
};

// Represente une cellule qui ne change pas d'etat.
class CelluleObstacle final : public Cellule {
    public:
    // Cree une cellule obstacle.
    explicit CelluleObstacle(bool vivante=false) : Cellule(vivante) {
    }

    // Confirme que la cellule est un obstacle.
    bool estObstacle() const override {
        return true;
    }

    // Ignore les changements d'etat.
    void setEtat(EtatCellule* nouvelEtat) override;
    // Copie la cellule obstacle.
    Cellule* clonerCellule() const override;
};
