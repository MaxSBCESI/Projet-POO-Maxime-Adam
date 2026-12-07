#include "TestUtils.hpp"

void enregistrerTestsCelluleRegle(std::vector<TestsUnitaires::CasTest>&);
void enregistrerTestsTopologieGrille(std::vector<TestsUnitaires::CasTest>&);
void enregistrerTestsFichiersMotifs(std::vector<TestsUnitaires::CasTest>&);

int main() {
    std::vector<TestsUnitaires::CasTest> tests;
    enregistrerTestsCelluleRegle(tests);
    enregistrerTestsTopologieGrille(tests);
    enregistrerTestsFichiersMotifs(tests);
    return TestsUnitaires::executer(tests) == 0 ? 0 : 1;
}
