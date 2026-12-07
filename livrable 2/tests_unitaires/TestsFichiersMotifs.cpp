
#include "TestUtils.hpp"
#include "BibliothequeMotifs.hpp"
#include "EcrivainFichier.hpp"
#include "LecteurFichier.hpp"
#include "Grille.hpp"
#include <sstream>

using namespace TestsUnitaires;

void enregistrerTestsFichiersMotifs(std::vector<CasTest>& tests) {

    // Test 1 : lecture d'une matrice valide avec obstacles.
    tests.push_back({"Lecteur : matrice valide avec obstacles", [] {
        std::istringstream in("2 3\n1 0 2\n3 1 0\n");
        Grille g = LecteurFichier().lire(in);

        exiger(g.getLignes() == 2 && g.getColonnes() == 3,
               "dimensions lues incorrectes");

        exiger(g.getCellule(0,0).estVivante(),
               "cellule vivante mal lue");

        exiger(g.getCellule(0,2).estObstacle() &&
               !g.getCellule(0,2).estVivante(),
               "obstacle mort mal lu");

        exiger(g.getCellule(1,0).estObstacle() &&
               g.getCellule(1,0).estVivante(),
               "obstacle vivant mal lu");
    }});

    // Test 2 : placement d'un motif, gestion des bords et des obstacles.
    tests.push_back({"Grille : placement de motif, bords rognés et obstacle préservé", [] {
        BibliothequeMotifs b;
        Grille g(3,3);

        g.definirObstacle(0,0,false);
        g.placerMotif(*b.getMotif("bloc"), {0,0});

        exiger(g.getCellule(0,0).estObstacle(),
               "le motif a écrasé l'obstacle");

        exiger(g.getCellule(0,1).estVivante() &&
               g.getCellule(1,0).estVivante() &&
               g.getCellule(1,1).estVivante(),
               "le motif n'a pas été placé");

        Grille bord(3,3);
        bord.placerMotif(*b.getMotif("bloc"), {2,2});

        exiger(bord.getCellule(2,2).estVivante(),
               "la partie du motif dans la grille n'a pas été placée");
    }});
}
