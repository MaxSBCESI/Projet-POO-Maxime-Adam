#include "Cellule.hpp"
#include <stdexcept>
// Cree une cellule vivante ou morte.
Cellule::Cellule(bool vivante) : etat_(vivante ? static_cast<EtatCellule*>(new EstVivante()) : static_cast<EtatCellule*>(new EstMorte())) {
}

// Cree une cellule avec un etat fourni.
Cellule::Cellule(EtatCellule* etatInitial) : etat_(etatInitial) {
    if (!etat_) throw std::invalid_argument("État de cellule absent");
}

// Libere l'etat possede par la cellule.
Cellule::~Cellule() {
    delete etat_;
}

// Copie l'etat de la cellule.
Cellule::Cellule(const Cellule& autre) : etat_(autre.etat_->cloner()) {
}

// Remplace l'etat par une copie.
Cellule& Cellule::operator=(const Cellule& autre) {
    if (this != &autre) {
        EtatCellule* copie = autre.etat_->cloner();
        delete etat_;
        etat_ = copie;
    }

    return *this;
}

// Indique si la cellule est vivante.
bool Cellule::estVivante() const {
    return etat_->estVivante();
}

// Retourne l'etat actuel.
const EtatCellule& Cellule::getEtat() const {
    return *etat_;
}

// Remplace l'etat actuel.
void Cellule::setEtat(EtatCellule* nouvelEtat) {
    if (!nouvelEtat) throw std::invalid_argument("Nouvel état absent");
    if (nouvelEtat != etat_) {
        delete etat_;
        etat_ = nouvelEtat;
    }

}

// Cree une copie de la cellule.
Cellule* Cellule::clonerCellule() const {
    return new Cellule(*this);
}

// Cree une copie de l'obstacle.
Cellule* CelluleObstacle::clonerCellule() const {
    return new CelluleObstacle(estVivante());
}

// Ignore le changement d'etat.
void CelluleObstacle::setEtat(EtatCellule* nouvelEtat) {
    delete nouvelEtat;
}
