#include "traceur.hpp"

#include <print>
#include <vector>

int main()
{
    std::println("\n=== Variante 1 : push_back sans reserve ===");
    {
        std::vector<Traceur> v;

        v.push_back(Traceur{"A"});
        v.push_back(Traceur{"B"});
        v.push_back(Traceur{"C"});
    }

    std::println("\n=== Variante 2 : push_back avec reserve ===");
    {
        std::vector<Traceur> v;
        v.reserve(3);

        v.push_back(Traceur{"A"});
        v.push_back(Traceur{"B"});
        v.push_back(Traceur{"C"});
    }

    std::println("\n=== Variante 3 : emplace_back sans reserve ===");
    {
        std::vector<Traceur> v;

        v.emplace_back("A");
        v.emplace_back("B");
        v.emplace_back("C");
    }

    std::println("\n=== Variante 4 : emplace_back avec reserve ===");
    {
        std::vector<Traceur> v;
        v.reserve(3);

        v.emplace_back("A");
        v.emplace_back("B");
        v.emplace_back("C");
    }
}
