#pragma once

#include <string>
#include <string_view>
#include <utility>

namespace uin {

struct EtatCivil {
  std::string nom;
  std::string prenom;
};

class Personne {
public:
  virtual ~Personne() = default;

  [[nodiscard]] const std::string &nom() const {
    return etatCivil_.nom;
  }

  [[nodiscard]] const std::string &prenom() const {
    return etatCivil_.prenom;
  }

  [[nodiscard]] virtual std::string nomComplet() const {
    return prenom() + " " + nom();
  }

  [[nodiscard]] virtual std::string_view statut() const = 0;

protected:
  explicit Personne(EtatCivil etatCivil)
      : etatCivil_{std::move(etatCivil)} {}

  Personne(const Personne &) = default;
  Personne(Personne &&) noexcept = default;

  Personne &operator=(const Personne &) = default;
  Personne &operator=(Personne &&) noexcept = default;

  static void verifierNonVide(const std::string &valeur,
                              const std::string &champ);

private:
  EtatCivil etatCivil_;
};

} // namespace uin

