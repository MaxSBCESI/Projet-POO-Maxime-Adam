
#include <iostream>

#include "LancerJeu.hpp"

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Utilisation : " << argv[0]
                  << " <fichier_grille> [options]\n";
        return 1;
    }

    return LancerJeu::lancer(argc, argv);
}
