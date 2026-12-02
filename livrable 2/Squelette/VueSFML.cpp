// TODO : creer la fenetre SFML, dessiner la grille et traiter les evenements.
#include "VueSFML.hpp"
VueSFML::VueSFML(int l,int h) : largeur_(l), hauteur_(h), controleur_(bibliotheque_) {}
void VueSFML::afficher(const Grille&) {}
bool VueSFML::estOuverte() const { return ouverte_; }
void VueSFML::traiterEvenements(Grille&) {}
void VueSFML::placerMotif(const std::string&,Grille&,Position) {}
