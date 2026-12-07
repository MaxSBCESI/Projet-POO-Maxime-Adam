#include "TestJeu.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

#include "BibliothequeMotifs.hpp"
#include "EcrivainFichier.hpp"
#include "InterfaceUtilisateur.hpp"
#include "Jeu.hpp"
#include "LecteurFichier.hpp"
#include "Regle.hpp"
#include "VueConsole.hpp"

namespace {

// Vue sans affichage, ni fichier : permet de tester Jeu sans interface.
class VueMuette : public InterfaceUtilisateur {
public:
    void afficher(const Grille&) override {}
    bool estOuverte() const override { return true; }
    void traiterEvenements(Grille&) override {}
    bool estGraphique() const override { return false; }
};

bool verifier(bool condition, const std::string& nom) {
    std::cout << (condition ? "  [OK]    " : "  [ECHEC] ") << nom << '\n';
    return condition;
}

bool leve(const std::string& texte) {
    try {
        std::istringstream flux(texte);
        LecteurFichier().lire(flux);
    } catch (const std::runtime_error&) {
        return true;
    }
    return false;
}

const char* CLIGNOTANT_H =
    "5 5\n0 0 0 0 0\n0 0 0 0 0\n0 1 1 1 0\n0 0 0 0 0\n0 0 0 0 0\n";
const char* CLIGNOTANT_V =
    "5 5\n0 0 0 0 0\n0 0 1 0 0\n0 0 1 0 0\n0 0 1 0 0\n0 0 0 0 0\n";

}  // namespace

Grille TestJeu::construire(const std::string& texte, const Topologie& topologie) {
    std::istringstream flux(texte);
    return LecteurFichier().lire(flux, topologie);
}

bool TestJeu::testerGeneration(const Grille& initiale, const Grille& attendue, int iterations) {
    if (iterations <= 0) return initiale.estIdentique(attendue);
    VueMuette vue;
    const RegleDeLaVie regle;
    // Si la grille se stabilise avant, son état ne change plus : le résultat reste valable.
    Jeu jeu(initiale, regle, vue, iterations);
    jeu.lancer();
    return jeu.getGrille().estIdentique(attendue);
}

bool TestJeu::testerGenerations() {
    std::cout << "Générations (grille classique)\n";
    bool ok = true;
    ok &= verifier(testerGeneration(construire(CLIGNOTANT_H), construire(CLIGNOTANT_V), 1), "clignotant : 1 itération");
    ok &= verifier(testerGeneration(construire(CLIGNOTANT_H), construire(CLIGNOTANT_H), 2), "clignotant : 2 itérations");
    ok &= verifier(!testerGeneration(construire(CLIGNOTANT_H), construire(CLIGNOTANT_H), 1),
                   "le test détecte bien une grille différente");
    ok &= verifier(testerGeneration(construire(CLIGNOTANT_H), construire(CLIGNOTANT_H), 0), "0 itération : grille inchangée");
    ok &= verifier(testerGeneration(construire("4 4\n0 0 0 0\n0 1 1 0\n0 1 1 0\n0 0 0 0\n"),
                                    construire("4 4\n0 0 0 0\n0 1 1 0\n0 1 1 0\n0 0 0 0\n"), 10),
                   "bloc : stable après 10 itérations");
    ok &= verifier(testerGeneration(construire("3 3\n0 0 0\n0 1 0\n0 0 0\n"), construire("3 3\n0 0 0\n0 0 0\n0 0 0\n"), 1),
                   "cellule isolée : meurt");
    ok &= verifier(testerGeneration(construire("5 10\n0 0 1 0 0 0 0 0 0 0\n0 0 0 1 0 0 0 0 0 0\n0 1 1 1 0 0 0 0 0 0\n"
                                               "0 0 0 0 0 0 0 0 0 0\n0 0 0 0 0 0 0 0 0 0\n"),
                                    construire("5 10\n0 0 0 0 0 0 0 0 0 0\n0 0 0 1 0 0 0 0 0 0\n0 0 0 0 1 0 0 0 0 0\n"
                                               "0 0 1 1 1 0 0 0 0 0\n0 0 0 0 0 0 0 0 0 0\n"),
                                    4),
                   "planeur de l'énoncé : 4 itérations (décalage d'une case en diagonale)");
    return ok;
}

bool TestJeu::testerTopologieTorique() {
    std::cout << "Grille torique\n";
    bool ok = true;
    const char* coins = "5 5\n1 0 0 0 1\n0 0 0 0 0\n0 0 0 0 0\n0 0 0 0 0\n1 0 0 0 1\n";
    // Le coin (0,0) a pour voisins (4,4), (0,4) et (4,0) via le bouclage.
    const Grille torique = construire(coins, Topologie::torique());
    const Grille classique = construire(coins, Topologie::classique());
    ok &= verifier(torique.compterVoisinsVivants(0, 0) == 3, "torique : le coin (0,0) a 3 voisins vivants");
    ok &= verifier(classique.compterVoisinsVivants(0, 0) == 0, "classique : le coin (0,0) n'a aucun voisin vivant");

    const char* planeur =
        "6 6\n0 1 0 0 0 0\n0 0 1 0 0 0\n1 1 1 0 0 0\n0 0 0 0 0 0\n0 0 0 0 0 0\n0 0 0 0 0 0\n";
    ok &= verifier(testerGeneration(construire(planeur, Topologie::torique()), construire(planeur, Topologie::torique()), 24),
                   "torique 6x6 : le planeur fait le tour et revient en 24 itérations");
    ok &= verifier(!testerGeneration(construire(planeur), construire(planeur), 24),
                   "classique 6x6 : le planeur ne revient pas (il percute le bord)");
    return ok;
}

bool TestJeu::testerObstacles() {
    std::cout << "Obstacles\n";
    bool ok = true;
    // Obstacle mort : une cellule morte entourée de 3 vivantes devrait naître, pas un obstacle.
    ok &= verifier(testerGeneration(construire("3 3\n1 1 1\n0 2 0\n0 0 0\n"), construire("3 3\n0 1 0\n0 2 0\n0 0 0\n"), 1),
                   "obstacle mort : ne devient jamais vivant");
    // Obstacle vivant isolé : une cellule normale mourrait.
    ok &= verifier(testerGeneration(construire("3 3\n0 0 0\n0 3 0\n0 0 0\n"), construire("3 3\n0 0 0\n0 3 0\n0 0 0\n"), 3),
                   "obstacle vivant : ne meurt jamais");
    // Un obstacle vivant compte comme voisin vivant.
    ok &= verifier(testerGeneration(construire("3 3\n1 0 1\n0 3 0\n0 0 0\n"), construire("3 3\n0 1 0\n0 3 0\n0 0 0\n"), 1),
                   "obstacle vivant : compte comme voisin vivant");
    return ok;
}

bool TestJeu::testerMotifs() {
    std::cout << "Motifs\n";
    bool ok = true;
    const BibliothequeMotifs bibliotheque;

    Grille grille = construire("6 6\n0 0 0 0 0 0\n0 0 0 0 0 0\n0 0 0 0 0 0\n0 0 0 0 0 0\n0 0 0 0 0 0\n0 0 0 0 0 0\n");
    grille.placerMotif(*bibliotheque.getMotif("planeur"), {0, 0});
    ok &= verifier(grille.estIdentique(construire("6 6\n0 1 0 0 0 0\n0 0 1 0 0 0\n1 1 1 0 0 0\n0 0 0 0 0 0\n"
                                                  "0 0 0 0 0 0\n0 0 0 0 0 0\n")),
                   "placement d'un planeur");

    Grille bord = construire("3 3\n0 0 0\n0 0 0\n0 0 0\n");
    bord.placerMotif(*bibliotheque.getMotif("bloc"), {2, 2});  // dépasse : une seule cellule dans la grille
    ok &= verifier(bord.estIdentique(construire("3 3\n0 0 0\n0 0 0\n0 0 1\n")), "motif partiellement hors grille : rogné sans erreur");

    Grille obstacle = construire("3 3\n2 0 0\n0 0 0\n0 0 0\n");
    obstacle.placerMotif(*bibliotheque.getMotif("bloc"), {0, 0});
    ok &= verifier(obstacle.estIdentique(construire("3 3\n2 1 0\n1 1 0\n0 0 0\n")), "un motif ne modifie pas un obstacle");

    ok &= verifier(bibliotheque.getMotif("inconnu") == nullptr, "motif inconnu : nullptr");

    return ok;
}

bool TestJeu::testerVueConsole() {
    std::cout << "Affichage console\n";
    const Grille grille = construire("2 3\n1 0 2\n3 1 0\n");
    std::ostringstream sortie;
    std::streambuf* ancienFlux = std::cout.rdbuf(sortie.rdbuf());
    VueConsole vue("");
    vue.afficher(grille);
    std::cout.rdbuf(ancienFlux);

    const std::string affichage = sortie.str();
    return verifier(affichage.find("1 0 2\n3 1 0\n") != std::string::npos,
                    "la console affiche la matrice et conserve les codes des obstacles");
}

bool TestJeu::testerLecture() {
    std::cout << "Lecture / écriture de fichiers\n";
    bool ok = true;
    ok &= verifier(leve("2 2\n1 0\n1\n"), "valeur manquante : erreur");
    ok &= verifier(leve("2 2\n1 0\n1 7\n"), "valeur invalide : erreur");
    ok &= verifier(leve("0 3\n"), "dimensions nulles : erreur");
    ok &= verifier(leve("abc\n"), "en-tête invalide : erreur");
    ok &= verifier(leve("1 1\n1\n1\n"), "données en trop : erreur");
    ok &= verifier(leve(""), "fichier vide : erreur");

    bool absent = false;
    try {
        LecteurFichier().charger("/chemin/inexistant.txt");
    } catch (const std::runtime_error&) {
        absent = true;
    }
    ok &= verifier(absent, "fichier inexistant : erreur");

    const Grille origine = construire("2 3\n1 0 2\n3 1 0\n");
    std::ostringstream sortie;
    EcrivainFichier().ecrire(origine, sortie);
    std::istringstream relu(sortie.str());
    ok &= verifier(LecteurFichier().lire(relu).estIdentique(origine), "écriture puis relecture : grille identique");
    return ok;
}

int TestJeu::executerTous() {
    int echecs = 0;
    for (bool (*test)() : {&TestJeu::testerGenerations, &TestJeu::testerTopologieTorique, &TestJeu::testerObstacles,
                           &TestJeu::testerMotifs, &TestJeu::testerLecture, &TestJeu::testerVueConsole}) {
        if (!test()) ++echecs;
    }
    std::cout << (echecs == 0 ? "\nTous les tests sont passés.\n" : "\nDes tests ont échoué.\n");
    return echecs;
}
