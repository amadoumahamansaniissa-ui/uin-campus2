#include "traceur.hpp"

#include <print>
#include <utility>

Traceur::Traceur(std::string nom) : nom_{std::move(nom)} {
  std::println("+ construction de {}", nom_);
}

Traceur::Traceur(const Traceur &autre) : nom_{autre.nom_} {
  std::println("= copie de {}", nom_);
}

Traceur::~Traceur() { std::println("- destruction de {}", nom_); }
