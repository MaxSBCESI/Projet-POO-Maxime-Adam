#pragma once

#include <string>

#include "Runner.hpp"

// Mode console : calcule les n premieres iterations (ou moins si l'automate ne change plus)
// et ecrit l'etat de chaque iteration dans un fichier du dossier de sortie :
// iteration_0.txt (etat initial), iteration_1.txt, ...
class Console : public Runner {
public:
    Console(const std::string& outputDir, int iterations);

    void run(Game& game) override;

private:
    std::string outputDir_;
    int iterations_;
};
