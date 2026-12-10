#include "fragile.hpp"

#include <exception>
#include <print>

int main() {
  std::println("--- Construction avec exception ---");

  try {
    Fragile objet{true};
  } catch (const std::exception &e) {
    std::println("Exception : {}", e.what());
  }

  std::println("\n--- Construction sans exception ---");

  { Fragile objet{false}; }
}
