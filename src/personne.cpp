
#include "uincampus/personne.hpp"

#include <stdexcept>

namespace uin {

void Personne::verifierNonVide(const std::string &valeur,
                               const std::string &champ) {
  if (valeur.empty()) {
    throw std::invalid_argument(champ + " ne doit pas etre vide");
  }
}

} // namespace uin
