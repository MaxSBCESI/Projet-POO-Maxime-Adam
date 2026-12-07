all: main

CXX = clang++
# Options du professeur (-Wmost -Werror) ; WARN reste modifiable : make WARN="-Wall -Wextra -Werror"
WARN ?= -Wmost -Werror
# Le projet utilise std::clamp et <filesystem> : C++17 obligatoire.
override CXXFLAGS += -std=c++17 -g $(WARN)
override CPPFLAGS += -Iinclude
# Bibliothèques SFML placées APRÈS les sources (obligatoire avec l'éditeur de liens d'Ubuntu).
LDLIBS = -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-network -lsfml-system

# Programme : uniquement le dossier src (les tests ont leur propre main).
SRCS = $(shell find src -type f -name '*.cpp' -print | sed -e 's/ /\\\\ /g')
HEADERS = $(shell find include -type f \( -name '*.h' -o -name '*.hpp' \) -print)

# Sources du moteur (tout src sauf les fichiers SFML et le main).
CORE = $(filter-out src/main.cpp src/LancerJeu.cpp src/VueSFML.cpp src/ControleurClavier.cpp, $(SRCS))

main: $(SRCS) $(HEADERS)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(SRCS) -o "$@" $(LDLIBS)

main-debug: $(SRCS) $(HEADERS)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -U_FORTIFY_SOURCE -O0 $(SRCS) -o "$@" $(LDLIBS)

# Tests : compilation et exécution (ne nécessitent pas SFML).
tests_unitaires_bin: $(CORE) $(HEADERS) $(wildcard tests_unitaires/*)
	$(CXX) $(CPPFLAGS) -Itests_unitaires $(CXXFLAGS) $(CORE) tests_unitaires/*.cpp -o "$@"

tests_integration_bin: $(CORE) $(HEADERS) $(wildcard tests/*)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(CORE) tests/*.cpp -o "$@"

tests: tests_unitaires_bin tests_integration_bin
	./tests_unitaires_bin
	./tests_integration_bin

clean:
	rm -f main main-debug tests_unitaires_bin tests_integration_bin
