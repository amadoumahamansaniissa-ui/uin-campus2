#ifndef UINCAMPUS_MATRICE_HPP
#define UINCAMPUS_MATRICE_HPP

#include <cassert>
#include <cstddef>
#include <initializer_list>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace uin {

class Matrice {
public:
  Matrice(std::size_t lignes, std::size_t colonnes, double valeur = 0.0);

  Matrice(std::initializer_list<std::initializer_list<double>> valeurs);

  [[nodiscard]] std::size_t lignes() const noexcept;
  [[nodiscard]] std::size_t colonnes() const noexcept;

  double &operator()(std::size_t i, std::size_t j);
  const double &operator()(std::size_t i, std::size_t j) const;

  Matrice &operator+=(const Matrice &autre);
  Matrice &operator-=(const Matrice &autre);

  Matrice &operator*=(double scalaire);

  [[nodiscard]] Matrice transposee() const;

  friend Matrice operator+(Matrice gauche, const Matrice &droite);
  friend Matrice operator-(Matrice gauche, const Matrice &droite);
  friend Matrice operator*(Matrice gauche, double scalaire);
  friend Matrice operator*(double scalaire, Matrice droite);
  friend Matrice operator*(const Matrice &gauche, const Matrice &droite);

  friend bool operator==(const Matrice &gauche, const Matrice &droite);

  friend std::ostream &operator<<(std::ostream &os, const Matrice &matrice);

private:
  std::size_t lignes_;
  std::size_t colonnes_;
  std::vector<double> donnees_;

  [[nodiscard]] std::size_t indice(std::size_t i, std::size_t j) const;
  void verifierDimensions(const Matrice &autre) const;
};

} // namespace uin

#endif
