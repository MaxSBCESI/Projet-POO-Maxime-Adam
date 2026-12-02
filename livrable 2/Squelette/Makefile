CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Wpedantic -Werror -I.
SFML_FLAGS := $(shell pkg-config --cflags --libs sfml-graphics 2>/dev/null)
ifneq ($(strip $(SFML_FLAGS)),)
CXXFLAGS += -DGAMEOFLIFE_AVEC_SFML $(shell pkg-config --cflags sfml-graphics)
LDLIBS += $(SFML_FLAGS)
endif
SOURCES := $(filter-out main.cpp tests.cpp,$(wildcard *.cpp))

.PHONY: all clean test
all: game-of-life

game-of-life: $(SOURCES) main.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDLIBS)

tests_bin: $(SOURCES) tests.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDLIBS)

test: tests_bin
	./tests_bin

clean:
	rm -f game-of-life tests_bin
