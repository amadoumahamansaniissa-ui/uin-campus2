#include "uincampus/matrice.hpp"

#include <format>

namespace uin {

Matrice::Matrice(std::size_t lignes, std::size_t colonnes, double valeur)
    : lignes_{lignes}, colonnes_{colonnes},
      donnees_(lignes * colonnes, valeur) {}

Matrice::Matrice(std::initializer_list<std::initializer_list<double>> valeurs)
    : lignes_{valeurs.size()},
      colonnes_{valeurs.size() == 0 ? 0 : valeurs.begin()->size()} {
  donnees_.reserve(lignes_ * colonnes_);

  for (const auto &ligne : valeurs) {
    if (ligne.size() != colonnes_) {
      throw std::invalid_argument(
          "Toutes les lignes doivent avoir la meme longueur");
    }

    donnees_.insert(donnees_.end(), ligne.begin(), ligne.end());
  }
}

std::size_t Matrice::lignes() const noexcept { return lignes_; }

std::size_t Matrice::colonnes() const noexcept { return colonnes_; }

std::size_t Matrice::indice(std::size_t i, std::size_t j) const {
  assert(i < lignes_ && j < colonnes_);
  return i * colonnes_ + j;
}

double &Matrice::operator()(std::size_t i, std::size_t j) {
  return donnees_[indice(i, j)];
}

const double &Matrice::operator()(std::size_t i, std::size_t j) const {
  return donnees_[indice(i, j)];
}

void Matrice::verifierDimensions(const Matrice &autre) const {
  if (lignes_ != autre.lignes_ || colonnes_ != autre.colonnes_) {
    throw std::invalid_argument("Dimensions des matrices incompatibles");
  }
}

Matrice &Matrice::operator+=(const Matrice &autre) {
  verifierDimensions(autre);

  for (std::size_t i = 0; i < donnees_.size(); ++i) {
    donnees_[i] += autre.donnees_[i];
  }

  return *this;
}

Matrice &Matrice::operator-=(const Matrice &autre) {
  verifierDimensions(autre);

  for (std::size_t i = 0; i < donnees_.size(); ++i) {
    donnees_[i] -= autre.donnees_[i];
  }

  return *this;
}

Matrice &Matrice::operator*=(double scalaire) {
  for (double &valeur : donnees_) {
    valeur *= scalaire;
  }

  return *this;
}

Matrice operator+(Matrice gauche, const Matrice &droite) {
  gauche += droite;
  return gauche;
}

Matrice operator-(Matrice gauche, const Matrice &droite) {
  gauche -= droite;
  return gauche;
}

Matrice operator*(Matrice gauche, double scalaire) {
  gauche *= scalaire;
  return gauche;
}

Matrice operator*(double scalaire, Matrice droite) {
  droite *= scalaire;
  return droite;
}

Matrice operator*(const Matrice &gauche, const Matrice &droite) {
  if (gauche.colonnes_ != droite.lignes_) {
    throw std::invalid_argument(
        "Dimensions incompatibles pour le produit matriciel");
  }

  Matrice resultat(gauche.lignes_, droite.colonnes_);

  for (std::size_t i = 0; i < gauche.lignes_; ++i) {
    for (std::size_t j = 0; j < droite.colonnes_; ++j) {
      for (std::size_t k = 0; k < gauche.colonnes_; ++k) {
        resultat(i, j) += gauche(i, k) * droite(k, j);
      }
    }
  }

  return resultat;
}

bool operator==(const Matrice &gauche, const Matrice &droite) {
  return gauche.lignes_ == droite.lignes_ &&
         gauche.colonnes_ == droite.colonnes_ &&
         gauche.donnees_ == droite.donnees_;
}

Matrice Matrice::transposee() const {
  Matrice resultat(colonnes_, lignes_);

  for (std::size_t i = 0; i < lignes_; ++i) {
    for (std::size_t j = 0; j < colonnes_; ++j) {
      resultat(j, i) = (*this)(i, j);
    }
  }

  return resultat;
}

std::ostream &operator<<(std::ostream &os, const Matrice &matrice) {
  for (std::size_t i = 0; i < matrice.lignes_; ++i) {
    for (std::size_t j = 0; j < matrice.colonnes_; ++j) {
      os << std::format("{:8.2f}", matrice(i, j));
    }
    os << '\n';
  }

  return os;
}

} // namespace uin
