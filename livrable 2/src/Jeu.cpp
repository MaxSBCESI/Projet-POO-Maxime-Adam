#include "Jeu.hpp"

#include <algorithm>
#include <chrono>
#include <filesystem>
#include <string>

Jeu::Jeu(Grille grille, const Regle& regle, InterfaceUtilisateur& vue, int maxIter)
    : grille(grille),
      regle(regle),
      vue(vue),
      maxIterations(maxIter > 0 ? maxIter : 0) {}

int Jeu::getDelai() const {
    return delai;
}

void Jeu::definirDelai(int ms) {
    delai = std::clamp(ms, DELAI_MIN, DELAI_MAX);
}

bool Jeu::limiteAtteinte() const {
    return maxIterations > 0 && generation >= maxIterations;
}

bool Jeu::executerIteration() {
    const bool changement = grille.mettreAJour(regle);
    if (changement) ++generation;  // generation = numéro de l'état courant
    stabilise = !changement;
    return changement;
}

void Jeu::sauvegarderGeneration() {
    const std::string dossier = vue.dossierSortie();
    if (dossier.empty()) return;
    const std::filesystem::path chemin = std::filesystem::path(dossier) / ("iteration_" + std::to_string(generation) + ".txt");
    ecrivain.sauvegarder(grille, chemin.string());
}

// Mode graphique : on traite les événements et on dessine jusqu'à la fin de la durée choisie.
void Jeu::attendreFinDuDelai() {
    const auto debut = std::chrono::steady_clock::now();
    do {
        vue.traiterEvenements(grille);
        if (!vue.estOuverte() || arretDemande) return;
        vue.afficher(grille);
    } while (std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - debut).count() <
             delai);
}

void Jeu::lancer() {
    arretDemande = false;
    const bool graphique = vue.estGraphique();

    if (!graphique) sauvegarderGeneration();  // itération 0
    vue.afficher(grille);

    while (!arretDemande && vue.estOuverte() && !limiteAtteinte()) {
        if (graphique) {
            attendreFinDuDelai();
            if (!vue.estOuverte() || arretDemande) break;
            if (estEnPause || vue.estEnPause()) continue;
        } else {
            vue.traiterEvenements(grille);
        }

        const bool changement = executerIteration();
        // Console : l'exécution s'arrête quand l'automate n'évolue plus.
        // Graphique : la fenêtre reste ouverte (on peut encore ajouter des motifs).
        if (!graphique && !changement) break;

        vue.afficher(grille);
        if (!graphique) sauvegarderGeneration();
    }
}
