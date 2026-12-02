#pragma once
#include "Grille.hpp"

class InterfaceUtilisateur {
public:
    virtual ~InterfaceUtilisateur() = default;
    virtual void afficher(const Grille& grille) = 0;
    virtual bool estOuverte() const = 0;
    virtual void traiterEvenements(Grille& grille) = 0;
    virtual bool estEnPause() const { return false; }
    virtual unsigned int getDelaiMs() const { return 0; }
};
