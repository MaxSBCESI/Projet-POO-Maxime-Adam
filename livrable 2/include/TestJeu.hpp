#pragma once

#include <string>

#include "Grille.hpp"
#include "Topologie.hpp"

// Tests unitaires (sans framework externe) : chaque fonction affiche ses résultats
// et retourne true si tout est correct.
class TestJeu {
public:
    // Fonction paramétrée demandée par l'énoncé : après `iterations` générations,
    // la grille initiale doit être identique à la grille attendue.
    static bool testerGeneration(const Grille& initiale, const Grille& attendue, int iterations);

    static bool testerGenerations();
    static bool testerTopologieTorique();
    static bool testerObstacles();
    static bool testerMotifs();
    static bool testerLecture();
    static bool testerVueConsole();

    // Lance tous les tests et retourne le nombre de groupes en échec.
    static int executerTous();

    // Construit une grille depuis un texte au format de fichier.
    static Grille construire(const std::string& texte, const Topologie& topologie = Topologie::classique());
};
