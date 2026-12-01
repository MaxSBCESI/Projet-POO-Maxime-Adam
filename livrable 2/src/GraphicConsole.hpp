#pragma once

#include "Runner.hpp"

namespace sf {
class RenderWindow;
}

// Mode graphique : version orientee objet de l'exemple SFML fourni (fenetre + grille de cellules).
// C'est la seule classe qui utilise SFML : elle lit la grille du Game pour la dessiner,
// mais le Game ne depend pas d'elle.
//
// La simulation demarre des le lancement. La duree entre deux iterations est modifiable
// pendant l'execution : taper un nombre de millisecondes dans la console puis Entree.
// La fenetre se ferme quand l'automate n'evolue plus ou apres maxIterations iterations.
class GraphicConsole : public Runner {
public:
    explicit GraphicConsole(int maxIterations);

    void run(Game& game) override;

private:
    // Dessine la grille (equivalent de renderGrid de l'exemple)
    void renderGrid(sf::RenderWindow& window, const Grid& grid) const;

    int maxIterations_;
};
