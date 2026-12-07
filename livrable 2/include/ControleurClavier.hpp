#pragma once

#include <map>
#include <string>
#include <vector>

#include <SFML/Window/Keyboard.hpp>

#include "BibliothequeMotifs.hpp"
#include "Grille.hpp"
#include "Position.hpp"
#include "StructureDemande.hpp"

// Traduit les touches du clavier en demandes de placement de motifs.
class ControleurClavier {
public:
    ControleurClavier();

    // Une touche reconnue crée une demande mise en attente (à la position de la souris).
    void traiterTouche(sf::Keyboard::Key touche, Position position);
    StructureDemande creerDemande(const std::string& idMotif, Position position) const;
    void executerDemande(const StructureDemande& demande, Grille& grille) const;
    // Exécute puis vide les demandes en attente.
    void executerDemandesEnAttente(Grille& grille);

    // Texte d'aide listant les touches.
    std::string aide() const;

private:
    BibliothequeMotifs bibliotheque;
    std::map<sf::Keyboard::Key, std::string> touches;
    std::vector<StructureDemande> demandes;
};
