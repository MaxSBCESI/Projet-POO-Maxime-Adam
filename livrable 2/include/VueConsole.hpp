#pragma once

#include <string>

#include "InterfaceUtilisateur.hpp"

class VueConsole : public InterfaceUtilisateur {
public:
    explicit VueConsole(std::string dossier);

    void afficher(const Grille& grille) override;
    bool estOuverte() const override { return true; }
    void traiterEvenements(Grille& grille) override;
    bool estGraphique() const override { return false; }
    std::string dossierSortie() const override { return dossier; }

private:
    std::string dossier;
    int iteration = 0;
};
