#include "traceur.hpp"

#include <print>

class Salle {
public:
  Salle() : tableau_{"tableau"}, projecteur_{"projecteur"} {
    std::println("Salle prête");
  }

  ~Salle() { std::println("Salle fermée"); }

private:
  Traceur tableau_;
  Traceur projecteur_;
};

int main() {
  Salle s;
  std::println("cours");
}
