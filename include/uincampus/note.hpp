#pragma once

#include "uincampus/regles.hpp"

namespace uin {

class Note {
public:
  explicit Note(double valeur);
  [[nodiscard]] static Note depuisBareme(double valeur, double bareme);

  [[nodiscard]] double valeur() const;

  [[nodiscard]] bool estValidante() const;

  [[nodiscard]] Mention mention() const;

private:
  double valeur_;
};

} // namespace uin
