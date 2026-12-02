// TODO : convertir les touches en demandes et appliquer les motifs.
#include "ControleurClavier.hpp"
StructureDemande ControleurClavier::creerDemande(const std::string& id, Position p) const { return {id,p}; }
void ControleurClavier::executerDemande(const StructureDemande&, Grille&) const {}
