#pragma once

#include <iosfwd>
#include <string>

#include "Grid.hpp"

// Lecture et ecriture des grilles dans le format du projet :
//   <lignes> <colonnes>
//   puis la matrice de 0 (morte) et de 1 (vivante) separes par des espaces.
// Toutes les erreurs sont signalees par une exception std::runtime_error avec un message clair.
class GridFile {
public:
    static Grid load(const std::string& path);
    static Grid parse(std::istream& in);

    static void save(const Grid& grid, const std::string& path);
    static void write(const Grid& grid, std::ostream& out);
};
