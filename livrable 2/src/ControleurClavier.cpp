#include "ControleurClavier.hpp"

#include <sstream>

ControleurClavier::ControleurClavier() {
    touches = {
        {sf::Keyboard::G, "planeur"},
        {sf::Keyboard::C, "clignotant"},
        {sf::Keyboard::B, "bloc"},
    };
}

void ControleurClavier::traiterTouche(sf::Keyboard::Key touche, Position position) {
    const auto it = touches.find(touche);
    if (it == touches.end()) return;
    demandes.push_back(creerDemande(it->second, position));
}

StructureDemande ControleurClavier::creerDemande(const std::string& idMotif, Position position) const {
    return StructureDemande{idMotif, position};
}

void ControleurClavier::executerDemande(const StructureDemande& demande, Grille& grille) const {
    const auto motif = bibliotheque.getMotif(demande.idMotif);
    if (!motif) return;
    grille.placerMotif(*motif, demande.position);
}

void ControleurClavier::executerDemandesEnAttente(Grille& grille) {
    for (const StructureDemande& demande : demandes) {
        executerDemande(demande, grille);
    }
    demandes.clear();
}

std::string ControleurClavier::aide() const {
    std::ostringstream texte;
    texte << "Touches (le motif est placé sous le curseur de la souris) :\n"
          << "  G : planeur     C : clignotant     B : bloc\n"
          << "  Espace : pause / reprise    Échap : quitter\n";
    return texte.str();
}