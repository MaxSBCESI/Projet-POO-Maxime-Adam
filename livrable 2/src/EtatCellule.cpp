// TODO : implementer le comportement polymorphe des etats.
#include "EtatCellule.hpp"
std::unique_ptr<EtatCellule> EstVivante::cloner() const { return nullptr; }
std::unique_ptr<EtatCellule> EstMorte::cloner() const { return nullptr; }
