#pragma once
#include "InterfaceUtilisateur.hpp"
#include "BibliothequeMotifs.hpp"
#include "ControleurClavier.hpp"
#ifdef GAMEOFLIFE_AVEC_SFML
#include <SFML/Graphics.hpp>
#endif

class VueSFML final : public InterfaceUtilisateur {
public:
    VueSFML(int largeur, int hauteur);
    void afficher(const Grille& grille) override;
    bool estOuverte() const override;
    void traiterEvenements(Grille& grille) override;
    bool estEnPause() const override { return enPause_; }
    unsigned int getDelaiMs() const override { return delaiMs_; }
private:
    void placerMotif(const std::string& id, Grille& grille, Position origine);
    int largeur_, hauteur_;
    bool ouverte_{true};
    bool enPause_{false};
    unsigned int delaiMs_{250};
    BibliothequeMotifs bibliotheque_;
    ControleurClavier controleur_;
#ifdef GAMEOFLIFE_AVEC_SFML
    sf::RenderWindow fenetre_;
#endif
};
