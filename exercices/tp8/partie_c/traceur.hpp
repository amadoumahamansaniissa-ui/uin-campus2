#pragma once

#include <print>
#include <string>

class Traceur {
public:
  explicit Traceur(std::string nom) : nom_{nom} {
    std::println("+ construction de {}", nom_);
  }

  Traceur(const Traceur &autre) : nom_{autre.nom_} {
    std::println("= copie de {}", nom_);
  }

  ~Traceur() { std::println("- destruction de {}", nom_); }

private:
  std::string nom_;
};
