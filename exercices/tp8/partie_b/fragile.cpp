#include "fragile.hpp"

#include <print>
#include <stdexcept>

Fragile::Fragile(bool echouer) : premier_{"premier"}, second_{"second"} {
  if (echouer) {
    throw std::runtime_error("Construction de Fragile impossible");
  }

  std::println("Fragile prête");
}

Fragile::~Fragile() { std::println("Fragile détruite"); }
