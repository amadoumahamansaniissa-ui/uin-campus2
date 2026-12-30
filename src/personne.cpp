#include "uincampus/personne.hpp"

#include <stdexcept>
#include <type_traits>

namespace uin {

void Personne::verifierNonVide(const std::string &valeur,
                               const std::string &champ) {
  if (valeur.empty()) {
    throw std::invalid_argument(champ + " ne doit pas etre vide");
  }
}

static_assert(std::is_abstract_v<Personne>);
static_assert(std::has_virtual_destructor_v<Personne>);
static_assert(!std::is_copy_constructible_v<Personne>);

} // namespace uin
