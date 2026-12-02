#pragma once
#include "Motif.hpp"
#include <map>
#include <optional>
#include <string>
class BibliothequeMotifs {
public:
    BibliothequeMotifs();
    std::optional<Motif> getMotif(const std::string& id) const;
    void ajouterMotif(const std::string& id, Motif motif);
private:
    std::map<std::string, Motif> motifs_;
};
