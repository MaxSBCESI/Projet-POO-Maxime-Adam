
cmake_minimum_required(VERSION 3.16)

project(JeuDeLaVie LANGUAGES CXX)

# Configuration du langage
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Recherche de SFML 2.6
find_package(SFML 2.6 COMPONENTS graphics window system REQUIRED)

# Fichiers sources communs au jeu et aux tests
set(COMMON_SOURCES
    src/BibliothequeMotifs.cpp
    src/Cellule.cpp
    src/ControleurClavier.cpp
    src/EcrivainFichier.cpp
    src/EtatCellule.cpp
    src/Grille.cpp
    src/Jeu.cpp
    src/LecteurFichier.cpp
    src/Regle.cpp
    src/Topologie.cpp
    src/VueConsole.cpp
    src/VueSFML.cpp
)

# Configuration des inclusions
set(COMMON_INCLUDE_DIR
    ${PROJECT_SOURCE_DIR}/include
)

# Exécutable du jeu
add_executable(game-of-life
    ${COMMON_SOURCES}
    src/LancerJeu.cpp
    src/main.cpp
)

target_include_directories(game-of-life PRIVATE
    ${COMMON_INCLUDE_DIR}
)

target_compile_definitions(game-of-life PRIVATE
    GAMEOFLIFE_AVEC_SFML
)

target_link_libraries(game-of-life PRIVATE
    sfml-graphics
    sfml-window
    sfml-system
)

# Exécutable des tests
add_executable(tests_bin
    ${COMMON_SOURCES}
    src/LancerJeu.cpp
    tests/TestJeu.cpp
    tests/tests.cpp
)

target_include_directories(tests_bin PRIVATE
    ${COMMON_INCLUDE_DIR}
)

target_compile_definitions(tests_bin PRIVATE
    GAMEOFLIFE_AVEC_SFML
)

target_link_libraries(tests_bin PRIVATE
    sfml-graphics
    sfml-window
    sfml-system
)

# Activation des tests CTest
enable_testing()

add_test(NAME tests_jeu COMMAND tests_bin)
