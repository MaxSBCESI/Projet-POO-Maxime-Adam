// TODO : initialiser les motifs et implementer leur recherche.
#include "BibliothequeMotifs.hpp"
BibliothequeMotifs::BibliothequeMotifs() = default;
std::optional<Motif> BibliothequeMotifs::getMotif(const std::string&) const { return std::nullopt; }
void BibliothequeMotifs::ajouterMotif(const std::string& id, Motif motif) { motifs_[id]=std::move(motif); }
