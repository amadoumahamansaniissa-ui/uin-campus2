#pragma once

#include "traceur.hpp"

class Fragile {
public:
  explicit Fragile(bool echouer);

  ~Fragile();

private:
  Traceur premier_;
  Traceur second_;
};
