#pragma once

#include <string>

class Traceur {
public:
  explicit Traceur(std::string nom);

  Traceur(const Traceur &autre);

  ~Traceur();

private:
  std::string nom_;
};
