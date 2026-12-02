// TODO : implementer la grille, les voisins, la mise a jour simultanee et les motifs.
#include "Grille.hpp"
#include <stdexcept>
Grille::Grille(int l, int c, std::unique_ptr<Topologie> t) : lignes_(l), colonnes_(c), topologie_(std::move(t)) {
    if (l <= 0 || c <= 0 || !topologie_) throw std::invalid_argument("Grille invalide");
    cellules_.resize(lignes_);
    for (auto& ligne : cellules_) for (int i=0; i<colonnes_; ++i) ligne.push_back(std::make_unique<Cellule>());
}
Grille::Grille(const Grille& a) : Grille(a.lignes_, a.colonnes_, std::make_unique<TopologieClassique>()) {}
Grille& Grille::operator=(const Grille&) { return *this; }
void Grille::definirObstacle(int l,int c,bool v) { verifierCoordonnees(l,c); cellules_[l][c]=std::make_unique<CelluleObstacle>(v); }
void Grille::verifierCoordonnees(int l,int c) const { if(l<0||l>=lignes_||c<0||c>=colonnes_) throw std::out_of_range("Coordonnees invalides"); }
const Cellule& Grille::getCellule(int l,int c) const { verifierCoordonnees(l,c); return *cellules_[l][c]; }
Cellule& Grille::getCellule(int l,int c) { verifierCoordonnees(l,c); return *cellules_[l][c]; }
int Grille::compterVoisinsVivants(int,int) const { return 0; }
bool Grille::mettreAJour(const Regle&) { return false; }
bool Grille::estIdentique(const Grille& a) const { return lignes_==a.lignes_ && colonnes_==a.colonnes_; }
void Grille::placerMotif(const Motif&,Position) {}
void Grille::definirTopologie(std::unique_ptr<Topologie> t) { if(!t) throw std::invalid_argument("Topologie absente"); topologie_=std::move(t); }
