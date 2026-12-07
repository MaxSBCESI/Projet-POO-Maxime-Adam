#pragma once

#include <iostream>
#include <string>

#include "Grille.hpp"
#include "Topologie.hpp"

// Lit une grille au format : "lignes colonnes" puis la matrice d'états.
// Codes : 0 morte, 1 vivante, (bonus) 2 obstacle mort, 3 obstacle vivant.
// Toutes les erreurs de format lèvent std::runtime_error avec un message clair.
class LecteurFichier {
public:
    Grille charger(const std::string& chemin, const Topologie& topologie = Topologie::classique()) const;
    Grille lire(std::istream& flux, const Topologie& topologie = Topologie::classique()) const;
};
