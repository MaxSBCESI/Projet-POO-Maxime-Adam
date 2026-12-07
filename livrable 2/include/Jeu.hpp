#pragma once

#include "EcrivainFichier.hpp"
#include "Grille.hpp"
#include "InterfaceUtilisateur.hpp"
#include "Regle.hpp"

// Orchestre la simulation. Ne dépend que d'abstractions (Regle, InterfaceUtilisateur).
class Jeu {
public:
    static constexpr int DELAI_MIN = 10;
    static constexpr int DELAI_MAX = 5000;
    static constexpr int DELAI_DEFAUT = 100;

    // maxIter <= 0 : pas de limite (mode graphique).
    Jeu(Grille grille, const Regle& regle, InterfaceUtilisateur& vue, int maxIter);

    // Boucle principale (console ou graphique selon la vue).
    void lancer();
    void arreter() { arretDemande = true; }
    void mettreEnPause() { estEnPause = true; }
    void reprendre() { estEnPause = false; }

    // Calcule une génération. Retourne true si la grille a changé.
    bool executerIteration();
    bool estStabilise() const { return stabilise; }

    const Grille& getGrille() const { return grille; }
    int getGeneration() const { return generation; }
    int getDelai() const;
    void definirDelai(int ms);

private:
    bool limiteAtteinte() const;
    void attendreFinDuDelai();
    void sauvegarderGeneration();

    Grille grille;
    const Regle& regle;
    InterfaceUtilisateur& vue;
    EcrivainFichier ecrivain;
    int maxIterations;
    bool estEnPause = false;
    bool stabilise = false;
    bool arretDemande = false;
    int generation = 0;
    int delai = DELAI_DEFAUT;
};
