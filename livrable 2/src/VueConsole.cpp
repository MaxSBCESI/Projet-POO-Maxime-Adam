#include "VueConsole.hpp"

#include <iostream>

#include "Grille.hpp"

VueConsole::VueConsole(std::string dossier) : dossier(dossier) {}

void VueConsole::afficher(const Grille& grille) {
    int vivantes = 0;
    std::cout << "\nGénération " << iteration++ << " ("
              << grille.getLignes() << " x " << grille.getColonnes() << ")\n";

    for (int ligne = 0; ligne < grille.getLignes(); ++ligne) {
        for (int colonne = 0; colonne < grille.getColonnes(); ++colonne) {
            if (colonne > 0) std::cout << ' ';
            const Cellule& cellule = grille.getCellule(ligne, colonne);
            int valeur = cellule.getEtat().convertirEnEntier();
            if (cellule.estObstacle()) valeur += 2;
            if (cellule.estVivante()) ++vivantes;
            std::cout << valeur;
        }
        std::cout << '\n';
    }
    std::cout << "Cellules vivantes : " << vivantes << "\n";
}

void VueConsole::traiterEvenements(Grille&) {
    // Rien à traiter en mode console.
}
