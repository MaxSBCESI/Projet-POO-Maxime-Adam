#include "VueSFML.hpp"

#include <algorithm>
#include <iostream>

#include "Grille.hpp"

VueSFML::VueSFML(int largeur, int hauteur)
    : sommets(sf::Quads), colonnes(largeur), lignes(hauteur), tailleCellule(10) {
    // Cellules de 10 px comme dans l'exemple, réduites/agrandies pour garder une fenêtre raisonnable.
    tailleCellule = std::clamp(800 / std::max(1, std::max(colonnes, lignes)), 1, 40);
    definirCouleurs();
    fenetre.create(sf::VideoMode(static_cast<unsigned>(colonnes * tailleCellule),
                                 static_cast<unsigned>(lignes * tailleCellule)),
                   "Jeu de la vie");
    fenetre.setFramerateLimit(60);
    std::cout << controleur.aide();
}

void VueSFML::definirCouleurs() {
    couleurFond = sf::Color::Black;
    couleurVivante = sf::Color::White;
    couleurObstacleVivant = sf::Color(255, 140, 0);
    couleurObstacleMort = sf::Color(90, 90, 90);
}

bool VueSFML::estOuverte() const { return fenetre.isOpen(); }

void VueSFML::mettreAJourTitre() {
    fenetre.setTitle(enPause ? "Jeu de la vie (pause)" : "Jeu de la vie");
}

Position VueSFML::positionSouris() const {
    const sf::Vector2i p = sf::Mouse::getPosition(fenetre);
    const int colonne = p.x / tailleCellule;
    const int ligne = p.y / tailleCellule;
    if (p.x < 0 || p.y < 0 || colonne >= colonnes || ligne >= lignes) {
        return Position{lignes / 2, colonnes / 2};  // souris hors fenêtre : on vise le centre
    }
    return Position{ligne, colonne};
}

void VueSFML::traiterEvenements(Grille& grille) {
    sf::Event evenement;
    while (fenetre.pollEvent(evenement)) {
        if (evenement.type == sf::Event::Closed) {
            fenetre.close();
        } else if (evenement.type == sf::Event::KeyPressed) {
            if (evenement.key.code == sf::Keyboard::Escape) {
                fenetre.close();
            } else if (evenement.key.code == sf::Keyboard::Space) {
                enPause = !enPause;
                mettreAJourTitre();
            } else {
                controleur.traiterTouche(evenement.key.code, positionSouris());
            }
        }
    }
    if (fenetre.isOpen()) {
        controleur.executerDemandesEnAttente(grille);
    }
}

void VueSFML::afficher(const Grille& grille) {
    fenetre.clear(couleurFond);
    sommets.clear();

    const float pas = static_cast<float>(tailleCellule);
    const float cote = tailleCellule >= 4 ? pas - 1.0f : pas;  // petit quadrillage visible
    for (int l = 0; l < grille.getLignes(); ++l) {
        for (int c = 0; c < grille.getColonnes(); ++c) {
            const Cellule& cellule = grille.getCellule(l, c);
            sf::Color couleur;
            if (cellule.estObstacle()) {
                couleur = cellule.estVivante() ? couleurObstacleVivant : couleurObstacleMort;
            } else if (cellule.estVivante()) {
                couleur = couleurVivante;
            } else {
                continue;
            }
            const float x = c * pas;
            const float y = l * pas;
            sommets.append(sf::Vertex(sf::Vector2f(x, y), couleur));
            sommets.append(sf::Vertex(sf::Vector2f(x + cote, y), couleur));
            sommets.append(sf::Vertex(sf::Vector2f(x + cote, y + cote), couleur));
            sommets.append(sf::Vertex(sf::Vector2f(x, y + cote), couleur));
        }
    }
    fenetre.draw(sommets);
    fenetre.display();
}
