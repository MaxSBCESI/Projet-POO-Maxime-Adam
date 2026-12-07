#include "Topologie.hpp"
#include <algorithm>
namespace {
    // Verifie qu'une position est dans la grille.
    bool estDansGrille(Position p, int lignes, int colonnes) {
        return p.ligne >= 0 && p.ligne < lignes && p.colonne >= 0 && p.colonne < colonnes;
    }

    // Recherche une position deja ajoutee.
    bool contientPosition(const std::vector<Position>& positions, Position recherche) {
        return std::any_of(positions.begin(), positions.end(), [&](const Position& p) {
            return p.ligne == recherche.ligne && p.colonne == recherche.colonne;
        }
        );
    }

}

// Calcule les voisins sans depasser les bords.
std::vector<Position> TopologieClassique::calculerVoisins(
Position centre, int lignes, int colonnes) const {
    std::vector<Position> voisins;
    for (int dl = -1; dl <= 1; ++dl)
    for (int dc = -1; dc <= 1; ++dc) {
        if (dl == 0 && dc == 0) continue;
        const Position candidat {
            centre.ligne + dl, centre.colonne + dc
        };
        if (estDansGrille(candidat, lignes, colonnes)) voisins.push_back(candidat);
    }

    return voisins;
}

// Calcule les voisins avec bords relies.
std::vector<Position> TopologieTorique::calculerVoisins(
Position centre, int lignes, int colonnes) const {
    std::vector<Position> voisins;
    if (lignes <= 0 || colonnes <= 0) return voisins;
    for (int dl = -1; dl <= 1; ++dl)
    for (int dc = -1; dc <= 1; ++dc)
    ajouterVoisinUnique(voisins, centre, dl, dc, lignes, colonnes);
    return voisins;
}

// Ajoute un voisin sans doublon.
void TopologieTorique::ajouterVoisinUnique(std::vector<Position>& voisins,
Position centre, int dl, int dc, int lignes, int colonnes) const {
    if (dl == 0 && dc == 0) return;
    const Position candidat {
        (centre.ligne + dl + lignes) % lignes,
        (centre.colonne + dc + colonnes) % colonnes
    };

    if (candidat.ligne == centre.ligne && candidat.colonne == centre.colonne) return;
    if (!contientPosition(voisins, candidat)) voisins.push_back(candidat);
}

// Retourne l'instance partagée de la topologie classique.
const Topologie& Topologie::classique() {
    static const TopologieClassique instance;
    return instance;
}

// Retourne l'instance partagée de la topologie torique.
const Topologie& Topologie::torique() {
    static const TopologieTorique instance;
    return instance;
}
