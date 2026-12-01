#pragma once

// Classe de base des etats d'une cellule.
// Chaque etat est une classe fille : on utilise le polymorphisme
class EtatCellule {
public:
    virtual ~EtatCellule() = default;
    virtual bool isAlive() const = 0;
};

// Etat "vivant"
class Alive : public EtatCellule {
public:
    bool isAlive() const override { return true; }

    // Un seul objet partage par toutes les cellules vivantes :
    // on evite de creer un objet par cellule a chaque iteration.
    static const Alive& instance();
};

// Etat "mort"
class Dead : public EtatCellule {
public:
    bool isAlive() const override { return false; }

    static const Dead& instance();
};
