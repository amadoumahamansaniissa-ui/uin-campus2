#pragma once

#include <print>
#include <string>
#include <utility>

class Traceur {
public:
    explicit Traceur(std::string nom)
        : nom_{std::move(nom)}
    {
        std::println("+ construction de {}", nom_);
    }

    Traceur(const Traceur& autre)
        : nom_{autre.nom_}
    {
        std::println("= copie de {}", nom_);
    }

    Traceur(Traceur&& autre) noexcept
        : nom_{std::move(autre.nom_)}
    {
        std::println("> déplacement de {}", nom_);
    }

    ~Traceur()
    {
        std::println("- destruction de {}", nom_);
    }

private:
    std::string nom_;
};
