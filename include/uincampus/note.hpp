#pragma once

#include "uincampus/regles.hpp"

#include <expected>
#include <string>

namespace uin {

class Note {
public:
  explicit Note(double valeur);

  [[nodiscard]] static Note depuisBareme(double valeur, double bareme);

  [[nodiscard]] static std::expected<Note, std::string>
  essayer(double valeur);

  [[nodiscard]] double valeur() const;

  [[nodiscard]] bool estValidante() const;

  [[nodiscard]] Mention mention() const;

private:
  double valeur_;
};

} // namespace uin
