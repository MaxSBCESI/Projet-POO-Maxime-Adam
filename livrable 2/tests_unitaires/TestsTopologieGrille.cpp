
#include "TestUtils.hpp"
#include "Grille.hpp"
#include "Regle.hpp"

using namespace TestsUnitaires;

void enregistrerTestsTopologieGrille(std::vector<CasTest>& tests) {

    // Test 1 : topologie classique.
    tests.push_back({"Topologie classique : 8 voisins au centre", [] {
        auto v = Topologie::classique().calculerVoisins({1,1}, 3, 3);

        exiger(v.size() == 8,
               "le centre doit avoir 8 voisins");
    }});

    // Test 2 : topologie torique.
    tests.push_back({"Topologie torique : 8 voisins au centre et au coin", [] {
        auto centre = Topologie::torique().calculerVoisins({1,1}, 3, 3);
        auto coin = Topologie::torique().calculerVoisins({0,0}, 3, 3);

        exiger(centre.size() == 8 && coin.size() == 8,
               "une grille torique 3x3 doit fournir 8 voisins uniques");
    }});

    // Test 3 : évolution du clignotant.
    tests.push_back({"Grille : oscillateur clignotant", [] {
        Grille g(5,5);
        RegleDeLaVie r;

        for (int l = 1; l <= 3; ++l)
            g.getCellule(l,2).setEtat(new EstVivante());

        exiger(g.mettreAJour(r),
               "la première génération doit changer");

        exiger(g.getCellule(2,1).estVivante() &&
               g.getCellule(2,2).estVivante() &&
               g.getCellule(2,3).estVivante(),
               "le clignotant doit devenir horizontal");

        exiger(g.mettreAJour(r),
               "la deuxième génération doit changer");

        exiger(g.getCellule(1,2).estVivante() &&
               g.getCellule(2,2).estVivante() &&
               g.getCellule(3,2).estVivante(),
               "le clignotant doit redevenir vertical");
    }});

    // Test 4 : influence des bords opposés en topologie torique.
    tests.push_back({"Grille torique : influence des bords opposés pendant une génération", [] {
        Grille torique(5, 5, Topologie::torique());
        Grille classique(5, 5, Topologie::classique());
        RegleDeLaVie regle;

        Position positions[] = {
            {0, 4},
            {4, 0},
            {4, 4}
        };

        for (const Position& position : positions) {
            torique.getCellule(position.ligne, position.colonne)
                   .setEtat(new EstVivante());

            classique.getCellule(position.ligne, position.colonne)
                     .setEtat(new EstVivante());
        }

        exiger(torique.compterVoisinsVivants(0, 0) == 3,
               "la grille torique ne compte pas les voisins des bords opposés");

        exiger(classique.compterVoisinsVivants(0, 0) == 0,
               "la grille classique compte des voisins situés aux bords opposés");

        torique.mettreAJour(regle);
        classique.mettreAJour(regle);

        exiger(torique.getCellule(0, 0).estVivante(),
               "la cellule torique aurait dû naître");

        exiger(!classique.getCellule(0, 0).estVivante(),
               "la cellule classique ne devrait pas naître");
    }});
}
