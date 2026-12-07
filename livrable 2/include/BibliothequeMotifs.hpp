#pragma once

#include <map>
#include <string>
#include <vector>

#include "Motif.hpp"

class BibliothequeMotifs {
public:
    // Charge les motifs par défaut : planeur, clignotant, bloc.
    BibliothequeMotifs();

    // Retourne le motif demandé, ou nullptr si l'identifiant est inconnu.
    const Motif* getMotif(const std::string& id) const;
    void ajouterMotif(const std::string& id, const Motif& motif);
    std::vector<std::string> identifiants() const;

private:
    std::map<std::string, Motif> motifs;
};
