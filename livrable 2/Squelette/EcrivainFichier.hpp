#pragma once
#include "Grille.hpp"
#include <string>
class EcrivainFichier {
public:
    void sauvegarder(const Grille& grille, const std::string& chemin) const;
};
