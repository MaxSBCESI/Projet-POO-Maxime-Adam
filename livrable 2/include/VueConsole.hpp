#pragma once
#include "InterfaceUtilisateur.hpp"
class VueConsole final : public InterfaceUtilisateur {
public:
    void afficher(const Grille& grille) override;
    bool estOuverte() const override { return ouverte_; }
    void traiterEvenements(Grille& grille) override;
private: bool ouverte_{true};
};
