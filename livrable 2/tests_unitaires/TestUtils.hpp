#pragma once
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace TestsUnitaires {
    struct CasTest { std::string nom; void (*fonction)(); };
    inline int executer(const std::vector<CasTest>& tests) {
        int echecs = 0;
        std::cout << "\n========== TESTS UNITAIRES ==========\n";
        for (const auto& test : tests) {
            try {
                test.fonction();
                std::cout << "[OK]      " << test.nom << '\n';
            } catch (const std::exception& e) {
                ++echecs;
                std::cout << "[ECHEC]   " << test.nom << " : " << e.what() << '\n';
            } catch (...) {
                ++echecs;
                std::cout << "[ECHEC]   " << test.nom << " : exception inconnue\n";
            }
        }
        std::cout << "------------------------------------\n";
        std::cout << tests.size() - echecs << "/" << tests.size() << " tests réussis\n";
        return echecs;
    }
    inline void exiger(bool condition, const std::string& message) {
        if (!condition) throw std::runtime_error(message);
    }
    template<typename Exception, typename Fonction>
    void exigerException(Fonction fonction, const std::string& message) {
        try { fonction(); }
        catch (const Exception&) { return; }
        throw std::runtime_error(message);
    }
}
