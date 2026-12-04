#pragma once
#include "Cellule.hpp"
#include "Topologie.hpp"
#include "Motif.hpp"
#include "Position.hpp"
#include "Regle.hpp"
#include <vector>
// Gere les cellules et les generations.
class Grille {
    public:
    // Cree une grille avec sa topologie.
    Grille(int lignes, int colonnes, Topologie* topologie);
    // Libere les cellules et la topologie.
    ~Grille();
    // Copie une grille.
    Grille(const Grille& autre);
    // Affecte une copie de grille.
    Grille& operator=(const Grille& autre);
    // Transfere les ressources d'une grille.
    Grille(Grille&& autre) noexcept;
    // Affecte les ressources transferees.
    Grille& operator=(Grille&& autre) noexcept;
    // Place ou retire un obstacle.
    void definirObstacle(int ligne, int colonne, bool vivante);
    // Retourne le nombre de lignes.
    int getLignes() const {
        return lignes_;
    }

    // Retourne le nombre de colonnes.
    int getColonnes() const {
        return colonnes_;
    }

    // Accede a une cellule en lecture.
    const Cellule& getCellule(int ligne, int colonne) const;
    // Accede a une cellule modifiable.
    Cellule& getCellule(int ligne, int colonne);
    // Compte les voisins vivants.
    int compterVoisinsVivants(int ligne, int colonne) const;
    // Calcule et applique une generation.
    bool mettreAJour(const Regle& regle);
    // Compare deux grilles.
    bool estIdentique(const Grille& autre) const;
    // Place un motif dans la grille.
    void placerMotif(const Motif& motif, Position origine);
    // Change la topologie de la grille.
    void definirTopologie(Topologie* topologie);
    private:
    using EtatsFuturs = std::vector<std::vector<EtatCellule*>>;
    // Verifie les dimensions de la grille.
    void verifierDimensions(int lignes, int colonnes) const;
    // Verifie une position dans la grille.
    void verifierCoordonnees(int ligne, int colonne) const;
    // Cree les cellules initiales.
    void initialiserCellules();
    // Duplique la topologie.
    Topologie* clonerTopologie(const Topologie& topologie) const;
    // Calcule les prochains etats.
    EtatsFuturs calculerGeneration(const Regle& regle) const;
    // Detecte un changement de generation.
    bool generationModifieGrille(const EtatsFuturs& prochains) const;
    // Applique les nouveaux etats.
    void appliquerGeneration(EtatsFuturs prochains);
    // Compare les cellules une a une.
    bool verifierCellulesIdentiques(const Grille& autre) const;
    // Verifie le placement du motif.
    void verifierPlacementMotif(const Motif& motif, Position origine) const;
    // Active les cellules du motif.
    void appliquerMotif(const Motif& motif, Position origine);
    // Libere la memoire des cellules.
    void libererCellules();
    int lignes_, colonnes_;
    std::vector<std::vector<Cellule*>> cellules_;
    Topologie* topologie_;
};
