#pragma once
#include "Grille.hpp"
#include <memory>
#include <string>
class LecteurFichier {
public:
    static std::unique_ptr<Grille> charger(const std::string& chemin, std::unique_ptr<Topologie> topologie);
};
