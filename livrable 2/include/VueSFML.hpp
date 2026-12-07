#pragma once

#include <SFML/Graphics.hpp>

#include "ControleurClavier.hpp"
#include "InterfaceUtilisateur.hpp"

// Vue graphique SFML (version orientée objet du code fourni par l'enseignant).
class VueSFML : public InterfaceUtilisateur {
public:
    // largeur, hauteur : dimensions de la grille en nombre de cellules.
    VueSFML(int largeur, int hauteur);

    void afficher(const Grille& grille) override;
    bool estOuverte() const override;
    void traiterEvenements(Grille& grille) override;
    bool estGraphique() const override { return true; }
    bool estEnPause() const override { return enPause; }

    void definirCouleurs();

private:
    Position positionSouris() const;
    void mettreAJourTitre();

    sf::RenderWindow fenetre;
    ControleurClavier controleur;
    sf::VertexArray sommets;
    int colonnes;
    int lignes;
    int tailleCellule;
    bool enPause = false;

    sf::Color couleurFond;
    sf::Color couleurVivante;
    sf::Color couleurObstacleVivant;
    sf::Color couleurObstacleMort;
};
