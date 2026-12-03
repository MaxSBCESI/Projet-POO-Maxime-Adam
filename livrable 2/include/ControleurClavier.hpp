#pragma once
#include "StructureDemande.hpp"
#include "Grille.hpp"
#include "BibliothequeMotifs.hpp"
#include <string>
class ControleurClavier {
public:
    explicit ControleurClavier(BibliothequeMotifs& bibliotheque) : bibliotheque_(bibliotheque) {}
    StructureDemande creerDemande(const std::string& id, Position position) const;
    void executerDemande(const StructureDemande& demande, Grille& grille) const;
private:
    BibliothequeMotifs& bibliotheque_;
};
