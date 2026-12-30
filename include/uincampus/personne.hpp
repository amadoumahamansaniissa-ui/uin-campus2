
#pragma once

#include <string>
#include <utility>

namespace uin {

struct EtatCivil {
  std::string nom;
  std::string prenom;
};

class Personne {
public:
  [[nodiscard]] const std::string &nom() const {
    return etatCivil_.nom;
  }

  [[nodiscard]] const std::string &prenom() const {
    return etatCivil_.prenom;
  }

  [[nodiscard]] std::string nomComplet() const {
    return prenom() + " " + nom();
  }

protected:
  explicit Personne(EtatCivil etatCivil)
      : etatCivil_{std::move(etatCivil)} {}

  ~Personne() = default;

  Personne(const Personne &) = default;
  Personne(Personne &&) = default;

  Personne &operator=(const Personne &) = default;
  Personne &operator=(Personne &&) = default;

  static void verifierNonVide(const std::string &valeur,
                             const std::string &champ);

private:
  EtatCivil etatCivil_;
};

} // namespace uin
