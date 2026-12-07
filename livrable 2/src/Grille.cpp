#include "Grille.hpp"
#include <stdexcept>
// Cree une grille avec sa topologie.
Grille::Grille(int lignes, int colonnes, const Topologie& topologie)
    : lignes_(lignes), colonnes_(colonnes), topologie_(nullptr) {

    verifierDimensions(lignes, colonnes);
    topologie_ = clonerTopologie(topologie);

    try {
        initialiserCellules();
    }
    catch (...) {
        libererCellules();
        delete topologie_;
        topologie_ = nullptr;
        throw;
    }
}
// Copie la grille, ses cellules et sa topologie.
Grille::Grille(const Grille& autre)
    : lignes_(autre.lignes_),
      colonnes_(autre.colonnes_),
      topologie_(clonerTopologie(*autre.topologie_)) {

    try {
        cellules_.resize(lignes_);

        for (int l = 0; l < lignes_; ++l) {
            // Reserve la place necessaire pour toutes les cellules.
            cellules_[l].reserve(colonnes_);

            for (int c = 0; c < colonnes_; ++c) {
                cellules_[l].push_back(
                    autre.cellules_[l][c]->clonerCellule()
                );
            }
        }
    }
    catch (...) {
        libererCellules();
        delete topologie_;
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

    for (auto& ligne : cellules_) {
        // Reserve la capacite necessaire avant de creer les cellules.
        ligne.reserve(colonnes_);

        for (int c = 0; c < colonnes_; ++c) {
            ligne.push_back(new Cellule());
        }
    }
}

// Duplique le type de topologie.
Topologie* Grille::clonerTopologie(const Topologie& topologie) const {
    return topologie.cloner();
}

// Affecte une copie de grille (copie puis echange des membres).
Grille& Grille::operator=(const Grille& autre) {
    if (this != &autre) {
        Grille copie(autre);
        const int lignes = lignes_;
        const int colonnes = colonnes_;
        Topologie* topologie = topologie_;
        lignes_ = copie.lignes_;
        colonnes_ = copie.colonnes_;
        topologie_ = copie.topologie_;
        cellules_.swap(copie.cellules_);
        // La copie temporaire detruit les anciennes cellules et l'ancienne topologie.
        copie.lignes_ = lignes;
        copie.colonnes_ = colonnes;
        copie.topologie_ = topologie;
    }

    return *this;
}

// Verifie une position dans la grille.
void Grille::verifierCoordonnees(int l,int c) const {
    if(l<0||l>=lignes_||c<0||c>=colonnes_) throw std::out_of_range("Coordonnées hors grille");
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
void Grille::appliquerGeneration(EtatsFuturs& futurs) {
    for(int l=0;l<lignes_;++l) for(int c=0;c<colonnes_;++c) {
        if(!getCellule(l,c).estObstacle()) getCellule(l,c).setEtat(futurs[l][c]);
        else delete futurs[l][c];
        futurs[l][c]=nullptr;
    }

}

// Met la grille a jour d'une generation.
bool Grille::mettreAJour(const Regle& regle) {
    auto futurs = calculerGeneration(regle);

    try {
        if (!generationModifieGrille(futurs)) {
            for (auto& ligne : futurs) {
                for (auto* etat : ligne) {
                    delete etat;
                }
            }

            return false;
        }
    }
    catch (...) {
        for (auto& ligne : futurs) {
            for (auto* etat : ligne) {
                delete etat;
            }
        }

        throw;
    }

    appliquerGeneration(futurs);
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
    if (lignes_ != autre.lignes_ ||
        colonnes_ != autre.colonnes_ ||
        topologie_->nom() != autre.topologie_->nom()) {
        return false;
    }

    return verifierCellulesIdentiques(autre);
}

// Le motif peut depasser les bords : les cellules hors grille sont ignorees.
void Grille::verifierPlacementMotif(const Motif& motif, Position origine) const {
    (void)motif;
    (void)origine;
}

// Active les cellules du motif.
void Grille::appliquerMotif(const Motif& motif,Position origine) {
    for (const Position pos : motif.getCellules()) {
        const int ligne = origine.ligne + pos.ligne;
        const int colonne = origine.colonne + pos.colonne;
        if (ligne < 0 || ligne >= lignes_ || colonne < 0 || colonne >= colonnes_) continue;
        Cellule& cel = getCellule(ligne, colonne);
        if (!cel.estObstacle()) cel.setEtat(new EstVivante());
    }

}

// Place un motif a la position choisie.
void Grille::placerMotif(const Motif& motif,Position origine) {
    verifierPlacementMotif(motif,origine);
    appliquerMotif(motif,origine);
}

// Remplace la topologie de la grille.
void Grille::definirTopologie(const Topologie& topologie) {
    Topologie* nouvelleTopologie = clonerTopologie(topologie);
    delete topologie_;
    topologie_ = nouvelleTopologie;
}
