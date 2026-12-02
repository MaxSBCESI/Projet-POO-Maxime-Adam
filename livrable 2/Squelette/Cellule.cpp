// TODO : implementer la gestion de l'etat et le clonage polymorphe.
#include "Cellule.hpp"
#include <stdexcept>
Cellule::Cellule(bool) : etat_(nullptr) {}
Cellule::Cellule(std::unique_ptr<EtatCellule> etat) : etat_(std::move(etat)) {}
Cellule::Cellule(const Cellule&) : etat_(nullptr) {}
Cellule& Cellule::operator=(const Cellule&) { return *this; }
bool Cellule::estVivante() const { return etat_ && etat_->estVivante(); }
const EtatCellule& Cellule::getEtat() const { if (!etat_) throw std::logic_error("Etat non implemente"); return *etat_; }
void Cellule::setEtat(std::unique_ptr<EtatCellule> etat) { etat_ = std::move(etat); }
std::unique_ptr<Cellule> Cellule::clonerCellule() const { return std::make_unique<Cellule>(estVivante()); }
std::unique_ptr<Cellule> CelluleObstacle::clonerCellule() const { return std::make_unique<CelluleObstacle>(estVivante()); }

void CelluleObstacle::setEtat(std::unique_ptr<EtatCellule>) {}
