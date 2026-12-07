#include "LancerJeu.hpp"

#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <string>

#include "Jeu.hpp"
#include "LecteurFichier.hpp"
#include "Regle.hpp"
#include "Topologie.hpp"
#include "VueConsole.hpp"
#include "VueSFML.hpp"

namespace {

struct Options {
    std::string fichier;
    std::string mode;  // "console", "graphique" ou vide (on demande à l'utilisateur)
    bool torique = false;
    int iterations = -1;  // -1 : valeur par défaut du mode
    int delai = Jeu::DELAI_DEFAUT;
};

void afficherUsage(const char* programme) {
    std::cout << "Usage : " << programme << " <fichier> [options]\n"
              << "  <fichier>            grille initiale (première ligne : lignes colonnes)\n"
              << "Options :\n"
              << "  --mode=console|graphique   mode de fonctionnement (sinon demandé au lancement)\n"
              << "  --iterations=N             nombre maximal d'itérations (console : 50 par défaut)\n"
              << "  --delai=MS                 durée entre deux itérations en mode graphique ("
              << Jeu::DELAI_MIN << " à " << Jeu::DELAI_MAX << " ms, défaut " << Jeu::DELAI_DEFAUT << ")\n"
              << "  --torique                  grille torique (bords connectés)\n"
              << "  -h, --aide                 affiche cette aide\n";
}

bool analyserEntier(const std::string& texte, int& valeur) {
    try {
        std::size_t position = 0;
        valeur = std::stoi(texte, &position);
        return position == texte.size();
    } catch (const std::exception&) {
        return false;
    }
}

bool commencePar(const std::string& texte, const std::string& prefixe) {
    return texte.rfind(prefixe, 0) == 0;
}

// Retourne -1 si l'exécution peut continuer, sinon le code de sortie du programme.
int analyserArguments(int argc, char** argv, Options& options) {
    for (int i = 1; i < argc; ++i) {
        const std::string argument = argv[i];
        if (argument == "-h" || argument == "--aide") {
            afficherUsage(argv[0]);
            return 0;
        } else if (argument == "--torique") {
            options.torique = true;
        } else if (commencePar(argument, "--mode=")) {
            options.mode = argument.substr(7);
            if (options.mode != "console" && options.mode != "graphique") {
                std::cerr << "Mode inconnu : « " << options.mode << " » (console ou graphique)\n";
                return 1;
            }
        } else if (commencePar(argument, "--iterations=")) {
            if (!analyserEntier(argument.substr(13), options.iterations) || options.iterations < 1) {
                std::cerr << "Nombre d'itérations invalide : « " << argument.substr(13) << " »\n";
                return 1;
            }
        } else if (commencePar(argument, "--delai=")) {
            if (!analyserEntier(argument.substr(8), options.delai) || options.delai < Jeu::DELAI_MIN ||
                options.delai > Jeu::DELAI_MAX) {
                std::cerr << "Durée invalide : elle doit être comprise entre " << Jeu::DELAI_MIN << " et "
                          << Jeu::DELAI_MAX << " ms\n";
                return 1;
            }
        } else if (commencePar(argument, "-")) {
            std::cerr << "Option inconnue : « " << argument << " »\n";
            afficherUsage(argv[0]);
            return 1;
        } else if (options.fichier.empty()) {
            options.fichier = argument;
        } else {
            std::cerr << "Un seul fichier d'entrée est attendu.\n";
            return 1;
        }
    }
    return -1;
}

// Demande le mode à l'utilisateur ; retourne "" si l'entrée est fermée.
std::string demanderMode() {
    while (true) {
        std::cout << "Mode de fonctionnement : 1) console   2) graphique > " << std::flush;
        std::string reponse;
        if (!std::getline(std::cin, reponse)) return "";
        if (reponse == "1" || reponse == "console") return "console";
        if (reponse == "2" || reponse == "graphique") return "graphique";
        std::cout << "Choix invalide.\n";
    }
}

}  // namespace

int LancerJeu::lancer(int argc, char** argv) {
    Options options;
    const int code = analyserArguments(argc, argv, options);
    if (code >= 0) return code;

    if (options.fichier.empty()) {
        std::cerr << "Erreur : aucun fichier d'entrée.\n";
        afficherUsage(argv[0]);
        return 1;
    }

    
    // 1) Chargement de la grille
    const Topologie& topologie = options.torique ? Topologie::torique() : Topologie::classique();

    try {
        Grille grille = LecteurFichier().charger(options.fichier, topologie);

        std::cout << "Grille " << grille.getLignes() << " x " << grille.getColonnes()
                  << " chargée (topologie " << topologie.nom() << ").\n";

        // 2) Choix du mode
        std::string mode = options.mode.empty() ? demanderMode() : options.mode;

        if (mode.empty()) {
            std::cerr << "Aucun mode choisi.\n";
            return 1;
        }

        // 3) Assemblage et exécution
        const RegleDeLaVie regle;

        if (mode == "console") {
            const std::filesystem::path cheminEntree(options.fichier);
            const std::string nomDossier = cheminEntree.stem().string() + "_out";

            const std::string dossier = (cheminEntree.has_parent_path()
                ? cheminEntree.parent_path() / nomDossier
                : std::filesystem::path(nomDossier)).string();

            const int maxIterations = options.iterations > 0 ? options.iterations : 50;

            VueConsole vue(dossier);
            Jeu jeu(grille, regle, vue, maxIterations);

            jeu.lancer();

            std::cout << "\nTerminé : " << jeu.getGeneration() << " itération(s) calculée(s) ("
                      << (jeu.estStabilise() ? "la grille n'évolue plus" : "limite d'itérations atteinte")
                      << ").\nRésultats écrits dans le dossier « " << dossier << " ».\n";
        } else {
            VueSFML vue(grille.getColonnes(), grille.getLignes());

            Jeu jeu(grille, regle, vue, options.iterations > 0 ? options.iterations : 0);

            jeu.definirDelai(options.delai);
            jeu.lancer();

            std::cout << "Fenêtre fermée après " << jeu.getGeneration() << " itération(s).\n";
        }

    } catch (const std::exception& erreur) {
        std::cerr << "Erreur : " << erreur.what() << '\n';
        return 1;
    }

    return 0;
}

