#pragma once
#include "Grille.hpp"
#include "Regle.hpp"
#include "InterfaceUtilisateur.hpp"
#include "EcrivainFichier.hpp"
#include <memory>
#include <string>

class Jeu {
public:
    Jeu(std::unique_ptr<Grille> grille, std::unique_ptr<Regle> regle,
        std::unique_ptr<InterfaceUtilisateur> vue, int maxIterations,
        std::string dossierSortie);
    void lancer();
    void arreter();
    void mettreEnPause();
    void reprendre();
    bool executerIteration();
    bool estStabilise() const { return stabilise_; }
    const Grille& getGrille() const { return *grille_; }
private:
    void sauvegarderGeneration() const;
    std::unique_ptr<Grille> grille_;
    std::unique_ptr<Regle> regle_;
    std::unique_ptr<InterfaceUtilisateur> vue_;
    EcrivainFichier ecrivain_;
    int maxIterations_, iteration_{0};
    std::string dossierSortie_;
    bool enPause_{false}, arretee_{false}, stabilise_{false};
};
