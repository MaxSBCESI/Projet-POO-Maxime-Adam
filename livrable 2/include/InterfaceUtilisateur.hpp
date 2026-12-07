#pragma once

#include <string>

class Grille;

// Abstraction de la partie visuelle : Jeu (logique métier) ne connaît que cette interface.
class InterfaceUtilisateur {
public:
    virtual ~InterfaceUtilisateur() = default;

    virtual void afficher(const Grille& grille) = 0;
    virtual bool estOuverte() const = 0;
    virtual void traiterEvenements(Grille& grille) = 0;

    // Mode graphique : le Jeu temporise entre deux itérations et lit la durée dans la console.
    // Mode console : le Jeu enchaîne les itérations et écrit les fichiers de résultat.
    virtual bool estGraphique() const = 0;
    virtual bool estEnPause() const { return false; }
    // Dossier de sortie des fichiers (vide = pas d'écriture).
    virtual std::string dossierSortie() const { return ""; }
};
