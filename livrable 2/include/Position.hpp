#pragma once

// Coordonnées d'une cellule dans la grille (ligne, colonne), origine en haut à gauche.
struct Position {
    int ligne{0};
    int colonne{0};
};

inline bool operator==(const Position& a, const Position& b) {
    return a.ligne == b.ligne && a.colonne == b.colonne;
}

inline bool operator!=(const Position& a, const Position& b) {
    return !(a == b);
}