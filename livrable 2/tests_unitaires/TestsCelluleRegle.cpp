
#include "TestUtils.hpp"
#include "Cellule.hpp"
#include "Regle.hpp"

using namespace TestsUnitaires;

void enregistrerTestsCelluleRegle(std::vector<CasTest>& tests) {

    // Test 1 : construction des cellules vivantes et mortes.
    tests.push_back({"Cellule : construction vivante et morte", [] {
        Cellule vivante(true), morte(false);

        exiger(vivante.estVivante(), "la cellule devrait être vivante");
        exiger(!morte.estVivante(), "la cellule devrait être morte");
        exiger(!vivante.estObstacle() && !morte.estObstacle(),
               "une cellule normale ne doit pas être un obstacle");
    }});

    // Test 2 : conservation de l'état d'un obstacle.
    tests.push_back({"Obstacle : conservation de son état", [] {
        CelluleObstacle obstacle(true);

        obstacle.setEtat(new EstMorte());

        exiger(obstacle.estObstacle() && obstacle.estVivante(),
               "l'obstacle a changé d'état");
    }});

    // Test 3 : naissance selon la règle de Conway.
    tests.push_back({"Règle : naissance avec exactement 3 voisins", [] {
        RegleDeLaVie regle;
        Cellule morte(false);

        auto etat = regle.calculerProchainEtat(morte, 3);

        exiger(etat->estVivante(),
               "une cellule morte doit naître avec 3 voisins");

        delete etat;
    }});

    // Test 4 : survie avec 2 ou 3 voisins.
    tests.push_back({"Règle : survie avec 2 ou 3 voisins", [] {
        RegleDeLaVie regle;
        Cellule vivante(true);

        for (int n = 0; n <= 8; ++n) {
            auto etat = regle.calculerProchainEtat(vivante, n);

            exiger(etat->estVivante() == (n == 2 || n == 3),
                   "survie incorrecte pour n=" + std::to_string(n));

            delete etat;
        }
    }});
}

