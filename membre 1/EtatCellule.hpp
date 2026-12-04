#pragma once
// Definit l'interface des etats de cellule.
class EtatCellule {
    public:
    // Definit la destruction polymorphique.
    virtual ~EtatCellule() = default;
    // Indique si l'etat est vivant.
    virtual bool estVivante() const = 0;
    // Duplique l'etat actuel.
    virtual EtatCellule* cloner() const = 0;
    // Convertit l'etat en nombre.
    virtual int convertirEnEntier() const = 0;
};

// Represente l'etat vivant d'une cellule.
class EstVivante final : public EtatCellule {
    public:
    // Indique que la cellule est vivante ou morte.
    bool estVivante() const override {
        return true;
    }

    // Duplique cet etat.
    EtatCellule* cloner() const override;
    // Retourne la valeur numerique de l'etat.
    int convertirEnEntier() const override {
        return 1;
    }

};

// Represente l'etat mort d'une cellule.
class EstMorte final : public EtatCellule {
    public:
    // Indique que la cellule est morte.
    bool estVivante() const override {
        return false;
    }

    // Duplique l'etat mort.
    EtatCellule* cloner() const override;
    // Retourne la valeur 0.
    int convertirEnEntier() const override {
        return 0;
    }

};
