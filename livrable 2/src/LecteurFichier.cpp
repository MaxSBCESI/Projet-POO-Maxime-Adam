#include "LecteurFichier.hpp"

#include <fstream>
#include <stdexcept>
#include <string>

Grille LecteurFichier::charger(const std::string& chemin, const Topologie& topologie) const {
    std::ifstream fichier(chemin);
    if (!fichier) {
        throw std::runtime_error("Impossible d'ouvrir le fichier « " + chemin + " »");
    }
    return lire(fichier, topologie);
}

Grille LecteurFichier::lire(std::istream& flux, const Topologie& topologie) const {
    long long lignes = 0;
    long long colonnes = 0;
    if (!(flux >> lignes >> colonnes)) {
        throw std::runtime_error("En-tête invalide : la première ligne doit contenir « lignes colonnes »");
    }
    if (lignes <= 0 || colonnes <= 0) {
        throw std::runtime_error("Dimensions invalides : " + std::to_string(lignes) + " x " + std::to_string(colonnes));
    }
    constexpr long long MAX_CELLULES = 2000000LL;
    if (lignes > MAX_CELLULES || colonnes > MAX_CELLULES || lignes > MAX_CELLULES / colonnes) {
        throw std::runtime_error("Grille trop grande (maximum 2 millions de cellules)");
    }

    Grille grille(static_cast<int>(lignes), static_cast<int>(colonnes), topologie);
    for (int l = 0; l < lignes; ++l) {
        for (int c = 0; c < colonnes; ++c) {
            int valeur = 0;
            const std::string position = " (ligne " + std::to_string(l + 1) + ", colonne " + std::to_string(c + 1) + ")";
            if (!(flux >> valeur)) {
                throw std::runtime_error("Valeur manquante ou non numérique" + position);
            }
            if (valeur == 0 || valeur == 1) {
                grille.getCellule(l, c).setEtat(valeur == 1
                    ? static_cast<EtatCellule*>(new EstVivante())
                    : static_cast<EtatCellule*>(new EstMorte()));
            } else if (valeur == 2 || valeur == 3) {
                grille.definirObstacle(l, c, valeur == 3);
            } else {
                throw std::runtime_error("Valeur invalide « " + std::to_string(valeur) +
                    " » (attendu 0, 1, 2 ou 3)" + position);
            }
        }
    }

    std::string reste;
    if (flux >> reste) {
        throw std::runtime_error("Données en trop après la matrice (« " + reste + " »)");
    }
    return grille;
}
