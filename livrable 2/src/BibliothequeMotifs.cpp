#include "BibliothequeMotifs.hpp"

BibliothequeMotifs::BibliothequeMotifs() {
    ajouterMotif("planeur", Motif("Planeur", {{0, 1}, {1, 2}, {2, 0}, {2, 1}, {2, 2}}));
    ajouterMotif("clignotant", Motif("Clignotant", {{0, 0}, {0, 1}, {0, 2}}));
    ajouterMotif("bloc", Motif("Bloc", {{0, 0}, {0, 1}, {1, 0}, {1, 1}}));
}

const Motif* BibliothequeMotifs::getMotif(const std::string& id) const {
    const auto it = motifs.find(id);
    if (it == motifs.end()) return nullptr;
    return &it->second;
}

void BibliothequeMotifs::ajouterMotif(const std::string& id, const Motif& motif) {
    const auto it = motifs.find(id);
    if (it == motifs.end()) motifs.insert(std::map<std::string, Motif>::value_type(id, motif));
    else it->second = motif;
}

std::vector<std::string> BibliothequeMotifs::identifiants() const {
    std::vector<std::string> ids;
    ids.reserve(motifs.size());
    for (const auto& paire : motifs) ids.push_back(paire.first);
    return ids;
}