// TODO : implementer les regles de Conway.
#include "Regle.hpp"
std::unique_ptr<EtatCellule> RegleDeLaVie::calculerProchainEtat(const Cellule&, int) const { return std::make_unique<EstMorte>(); }
