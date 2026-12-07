
cmake_minimum_required(VERSION 3.16)
project(JeuDeLaVie LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CORE_SOURCES
    src/BibliothequeMotifs.cpp
    src/Cellule.cpp
    src/EcrivainFichier.cpp
    src/EtatCellule.cpp
    src/Grille.cpp
    src/Jeu.cpp
    src/LecteurFichier.cpp
    src/Regle.cpp
    src/Topologie.cpp
    src/VueConsole.cpp
)

# Tests unitaires
enable_testing()

add_executable(tests_unitaires_bin
    ${CORE_SOURCES}
    tests_unitaires/TestsCelluleRegle.cpp
    tests_unitaires/TestsTopologieGrille.cpp
    tests_unitaires/TestsFichiersMotifs.cpp
    tests_unitaires/main.cpp
)

target_include_directories(tests_unitaires_bin PRIVATE include tests_unitaires)

add_test(NAME tests_unitaires COMMAND tests_unitaires_bin)
# Tests d'intégration
add_executable(tests_integration_bin
    ${CORE_SOURCES}
    tests/TestJeu.cpp
    tests/tests.cpp
)

target_include_directories(tests_integration_bin PRIVATE include)

add_test(NAME tests_integration COMMAND tests_integration_bin)

# Interface graphique construite si SFML 2.6 est disponible.
find_package(SFML 2.6 COMPONENTS graphics window system QUIET)

if(SFML_FOUND)
    add_executable(game-of-life
        ${CORE_SOURCES}
        src/ControleurClavier.cpp
        src/VueSFML.cpp
        src/LancerJeu.cpp
        src/main.cpp
    )

    target_include_directories(game-of-life PRIVATE include)
    target_compile_definitions(game-of-life PRIVATE GAMEOFLIFE_AVEC_SFML)
    target_link_libraries(game-of-life PRIVATE sfml-graphics sfml-window sfml-system)
else()
message(WARNING "SFML 2.6 absent : les cibles de tests seront construites, mais pas l'application graphique.")
endif()
