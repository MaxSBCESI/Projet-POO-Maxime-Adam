#include "EtatCellule.hpp"
// Duplique l'etat vivant.
EtatCellule* EstVivante::cloner() const {
    return new EstVivante();
}

// Duplique l'etat mort.
EtatCellule* EstMorte::cloner() const {
    return new EstMorte();
}
