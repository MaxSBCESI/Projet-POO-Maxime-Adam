#include "Grille.hpp"
#include <stdexcept>
#include <utility>
// Cree une grille avec sa topologie.
Grille::Grille(int lignes, int colonnes, Topologie* topologie) : lignes_(lignes), colonnes_(colonnes), topologie_(topologie) {
    verifierDimensions(lignes, colonnes);
    if (!topologie_) throw std::invalid_argument("Topologie absente");
    try {
        initialiserCellules();
    } catch (...) {
        libererCellules();
        topologie_ = nullptr;
        throw;
    }

}

// Libere les cellules et la topologie.
Grille::~Grille() {
    libererCellules();
    delete topologie_;
}

// Libere toutes les cellules.
void Grille::libererCellules() {
    for (auto& ligne : cellules_) {
        for (Cellule* cellule : ligne) delete cellule;
        ligne.clear();
    }

    cellules_.clear();
}

// Verifie les dimensions demandees.
void Grille::verifierDimensions(int lignes, int colonnes) const {
    const long long nombre = static_cast<long long>(lignes) * colonnes;
    if (lignes <= 0 || colonnes <= 0 || nombre > 2000000) throw std::invalid_argument("Dimensions de grille invalides");
}

// Cree les cellules de la grille.
void Grille::initialiserCellules() {
    cellules_.resize(lignes_);
    for (auto& ligne : cellules_) for (int c = 0; c < colonnes_; ++c) ligne.push_back(new Cellule());
}

// Duplique le type de topologie.
Topologie* Grille::clonerTopologie(const Topologie& topologie) const {
    if (dynamic_cast<const TopologieTorique*>(&topologie)) return new TopologieTorique();
    return new TopologieClassique();
}

// Copie la grille et ses cellules.
Grille::Grille(const Grille& autre) : lignes_(autre.lignes_), colonnes_(autre.colonnes_), topologie_(clonerTopologie(*autre.topologie_)) {
    try {
        cellules_.resize(lignes_);
        for (int l=0;l<lignes_;++l) for (int c=0;c<colonnes_;++c) cellules_[l].push_back(autre.cellules_[l][c]->clonerCellule());
    }

    catch (...) {
        libererCellules();
        delete topologie_;
        throw;
    }

}

// Affecte une copie de grille.
Grille& Grille::operator=(const Grille& autre) {
    if (this != &autre) {
        Grille copie(autre);
        *this = std::move(copie);
    }

    return *this;
}

// Transfere les ressources de la grille.
Grille::Grille(Grille&& autre) noexcept : lignes_(autre.lignes_), colonnes_(autre.colonnes_), cellules_(std::move(autre.cellules_)), topologie_(autre.topologie_) {
    autre.lignes_=0;
    autre.colonnes_=0;
    autre.topologie_=nullptr;
}

// Transfere les ressources par affectation.
Grille& Grille::operator=(Grille&& autre) noexcept {
    if(this!=&autre) {
        libererCellules();
        delete topologie_;
        lignes_=autre.lignes_;
        colonnes_=autre.colonnes_;
        cellules_=std::move(autre.cellules_);
        topologie_=autre.topologie_;
        autre.lignes_=0;
        autre.colonnes_=0;
        autre.topologie_=nullptr;
    }

    return *this;
}

// Verifie une position dans la grille.
void Grille::verifierCoordonnees(int l,int c) const {
    if(l<0||l>=lignes_||c<0||c>=colonnes_) throw std::out_of_range("Coordonnees hors grille");
}

// Place un obstacle sur la grille.
void Grille::definirObstacle(int l,int c,bool vivante) {
    verifierCoordonnees(l,c);
    Cellule* nouvelle=new CelluleObstacle(vivante);
    delete cellules_[l][c];
    cellules_[l][c]=nouvelle;
}

// Accede a une cellule en lecture.
const Cellule& Grille::getCellule(int l,int c) const {
    verifierCoordonnees(l,c);
    return *cellules_[l][c];
}

// Accede a une cellule modifiable.
Cellule& Grille::getCellule(int l,int c) {
    verifierCoordonnees(l,c);
    return *cellules_[l][c];
}

// Compte les voisins vivants.
int Grille::compterVoisinsVivants(int l,int c) const {
    int n=0;
    const auto voisins=topologie_->calculerVoisins( {
        l,c
    }

    ,lignes_,colonnes_);
    for(const Position pos:voisins) if(getCellule(pos.ligne,pos.colonne).estVivante()) ++n;
    return n;
}

// Calcule les etats de la prochaine generation.
Grille::EtatsFuturs Grille::calculerGeneration(const Regle& regle) const {
    EtatsFuturs futurs(lignes_, std::vector<EtatCellule*>(colonnes_,nullptr));
    try {
        for(int l=0;l<lignes_;++l) for(int c=0;c<colonnes_;++c) {
            const Cellule& cel=getCellule(l,c);
            futurs[l][c]=cel.estObstacle()?cel.getEtat().cloner():regle.calculerProchainEtat(cel,compterVoisinsVivants(l,c));
        }
    }

    catch (...) {
        for(auto& ligne:futurs) for(auto* etat:ligne) delete etat;
        throw;
    }

    return futurs;
}

// Detecte un changement dans la grille.
bool Grille::generationModifieGrille(const EtatsFuturs& futurs) const {
    for(int l=0;l<lignes_;++l) for(int c=0;c<colonnes_;++c) if(futurs[l][c]->estVivante()!=getCellule(l,c).estVivante()) return true;
    return false;
}

// Applique les etats calcules.
void Grille::appliquerGeneration(EtatsFuturs futurs) {
    for(int l=0;l<lignes_;++l) for(int c=0;c<colonnes_;++c) {
        if(!getCellule(l,c).estObstacle()) getCellule(l,c).setEtat(futurs[l][c]);
        else delete futurs[l][c];
        futurs[l][c]=nullptr;
    }

}

// Met la grille a jour d'une generation.
bool Grille::mettreAJour(const Regle& regle) {
    auto futurs=calculerGeneration(regle);
    if(!generationModifieGrille(futurs)) {
        for(auto& ligne:futurs) for(auto* e:ligne) delete e;
        return false;
    }

    appliquerGeneration(std::move(futurs));
    return true;
}

// Compare les cellules des deux grilles.
bool Grille::verifierCellulesIdentiques(const Grille& autre) const {
    for(int l=0;l<lignes_;++l) for(int c=0;c<colonnes_;++c) {
        const Cellule& a=getCellule(l,c);
        const Cellule& b=autre.getCellule(l,c);
        if(a.estVivante()!=b.estVivante()||a.estObstacle()!=b.estObstacle()) return false;
    }

    return true;
}

// Verifie si deux grilles sont identiques.
bool Grille::estIdentique(const Grille& autre) const {
    return lignes_==autre.lignes_&&colonnes_==autre.colonnes_&&verifierCellulesIdentiques(autre);
}

// Verifie que le motif tient dans la grille.
void Grille::verifierPlacementMotif(const Motif& motif,Position origine) const {
    for(const Position pos:motif.getCellules()) verifierCoordonnees(origine.ligne+pos.ligne,origine.colonne+pos.colonne);
}

// Active les cellules du motif.
void Grille::appliquerMotif(const Motif& motif,Position origine) {
    for(const Position pos:motif.getCellules()) {
        Cellule& cel=getCellule(origine.ligne+pos.ligne,origine.colonne+pos.colonne);
        if(!cel.estObstacle()) cel.setEtat(new EstVivante());
    }

}

// Place un motif a la position choisie.
void Grille::placerMotif(const Motif& motif,Position origine) {
    verifierPlacementMotif(motif,origine);
    appliquerMotif(motif,origine);
}

// Remplace la topologie de la grille.
void Grille::definirTopologie(Topologie* topologie) {
    if(!topologie) throw std::invalid_argument("Topologie absente");
    if(topologie==topologie_) return;
    delete topologie_;
    topologie_=topologie;
}
