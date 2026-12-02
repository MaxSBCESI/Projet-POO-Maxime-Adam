// TODO : orchestrer la simulation, les sauvegardes et l'arret.
#include "Jeu.hpp"
#include <stdexcept>
Jeu::Jeu(std::unique_ptr<Grille> g,std::unique_ptr<Regle> r,std::unique_ptr<InterfaceUtilisateur> v,int max,std::string dossier)
 :grille_(std::move(g)),regle_(std::move(r)),vue_(std::move(v)),maxIterations_(max),dossierSortie_(std::move(dossier)) {
    if(!grille_||!regle_||!vue_||max<=0) throw std::invalid_argument("Jeu invalide");
}
void Jeu::lancer() {}
void Jeu::arreter() { arretee_=true; }
void Jeu::mettreEnPause() { enPause_=true; }
void Jeu::reprendre() { enPause_=false; }
bool Jeu::executerIteration() { return false; }
void Jeu::sauvegarderGeneration() const {}
