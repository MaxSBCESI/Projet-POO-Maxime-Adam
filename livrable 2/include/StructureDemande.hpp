#pragma once

#include <string>

#include "Position.hpp"

// Demande de placement d'un motif (produite par le clavier, exécutée sur la grille).
struct StructureDemande {
    std::string idMotif;
    Position position;
};
