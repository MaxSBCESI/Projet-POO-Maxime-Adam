#include "EcrivainFichier.hpp"

#include <filesystem>
#include <fstream>
#include <stdexcept>

void EcrivainFichier::sauvegarder(const Grille& grille, const std::string& chemin) const {
    const std::filesystem::path fichier(chemin);
    std::error_code erreur;
    if (fichier.has_parent_path()) {
        std::filesystem::create_directories(fichier.parent_path(), erreur);
        if (erreur) {
            throw std::runtime_error("Impossible de créer le dossier « " + fichier.parent_path().string() +
                                     " » : " + erreur.message());
        }
    }
    std::ofstream sortie(fichier);
    if (!sortie) {
        throw std::runtime_error("Impossible d'écrire le fichier « " + chemin + " »");
    }
    ecrire(grille, sortie);
}

void EcrivainFichier::ecrire(const Grille& grille, std::ostream& flux) const {
    flux << grille.getLignes() << ' ' << grille.getColonnes() << '\n';
    for (int l = 0; l < grille.getLignes(); ++l) {
        for (int c = 0; c < grille.getColonnes(); ++c) {
            if (c > 0) flux << ' ';
            const Cellule& cellule = grille.getCellule(l, c);
            int valeur = cellule.getEtat().convertirEnEntier();
            if (cellule.estObstacle()) valeur += 2;
            flux << valeur;
        }
        flux << '\n';
    }
}
