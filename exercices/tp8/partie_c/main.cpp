#include "traceur.hpp"

#include <print>
#include <vector>

int main() {
  std::println("\n=== Variante 1 : push_back sans reserve ===");
  {
    std::vector<Traceur> objets;

    objets.push_back(Traceur{"un"});
    objets.push_back(Traceur{"deux"});
    objets.push_back(Traceur{"trois"});
  }

  std::println("\n=== Variante 2 : emplace_back sans reserve ===");
  {
    std::vector<Traceur> objets;

    objets.emplace_back("un");
    objets.emplace_back("deux");
    objets.emplace_back("trois");
  }

  std::println("\n=== Variante 3 : push_back avec reserve ===");
  {
    std::vector<Traceur> objets;
    objets.reserve(3);

    objets.push_back(Traceur{"un"});
    objets.push_back(Traceur{"deux"});
    objets.push_back(Traceur{"trois"});
  }

  std::println("\n=== Variante 4 : emplace_back avec reserve ===");
  {
    std::vector<Traceur> objets;
    objets.reserve(3);

    objets.emplace_back("un");
    objets.emplace_back("deux");
    objets.emplace_back("trois");
  }
}
