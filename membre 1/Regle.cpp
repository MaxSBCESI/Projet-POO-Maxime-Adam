#include "Regle.hpp"
// Calcule le prochain etat selon Conway.
EtatCellule* RegleDeLaVie::calculerProchainEtat(const Cellule& cellule, int voisins) const {
    const bool vivante = cellule.estVivante() ? (voisins == 2 || voisins == 3) : (voisins == 3);
    return vivante ? static_cast<EtatCellule*>(new EstVivante()) : static_cast<EtatCellule*>(new EstMorte());
}
