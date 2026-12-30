#include "uincampus/note.hpp"

#include <expected>
#include <format>
#include <stdexcept>
#include <string>

namespace uin {

Note::Note(double valeur) : valeur_{valeur} {
  if (!estNoteValide(valeur_)) {
    throw std::invalid_argument(std::format(
        "Note invalide : {}. Elle doit être comprise entre {} et {}.",
        valeur_, noteMin, noteMax));
  }
}

Note Note::depuisBareme(double valeur, double bareme) {
  if (!(bareme > 0.0)) {
    throw std::invalid_argument(
        std::format("Bareme invalide : {}", bareme));
  }

  return Note{valeur * noteMax / bareme};
}

std::expected<Note, std::string> Note::essayer(double valeur) {
  if (!estNoteValide(valeur)) {
    return std::unexpected(
        std::format("Note invalide : {}. Elle doit être comprise entre {} et {}.",
                    valeur, noteMin, noteMax));
  }

  return Note{valeur};
}

double Note::valeur() const {
  return valeur_;
}

bool Note::estValidante() const {
  return valeur_ >= seuilValidation;
}

Mention Note::mention() const {
  return mentionPour(valeur_);
}

} // namespace uin
