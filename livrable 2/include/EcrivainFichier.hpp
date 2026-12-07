#pragma once

#include <iostream>
#include <string>

#include "Grille.hpp"

// Écrit une grille au même format que celui lu par LecteurFichier.
class EcrivainFichier {
public:
    // Crée les dossiers manquants. Lève std::runtime_error en cas d'échec.
    void sauvegarder(const Grille& grille, const std::string& chemin) const;
    void ecrire(const Grille& grille, std::ostream& flux) const;
};
