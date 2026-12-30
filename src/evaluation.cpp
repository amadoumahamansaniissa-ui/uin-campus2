#include "uincampus/evaluation.hpp"

#include <array>
#include <cassert>
#include <format>
#include <numeric>
#include <stdexcept>

namespace uin {

Note ModeEvaluation::noteFinale(std::span<const Note> epreuves) const {
  if (epreuves.size() != nombreEpreuves()) {
    throw std::invalid_argument(
        std::format("Nombre d'epreuves invalide : {} attendu(s), {} reçu(s)",
                    nombreEpreuves(), epreuves.size()));
  }

  return Note{calculer(epreuves)};
}

std::string ModeEvaluation::libelleEpreuve(std::size_t indice) const {
  assert(indice < nombreEpreuves());
  return libelle(indice);
}

std::unique_ptr<ModeEvaluation> ExamenSeul::cloner() const {
  return std::make_unique<ExamenSeul>(*this);
}

double ExamenSeul::calculer(std::span<const Note> epreuves) const {
  return epreuves[0].valeur();
}

std::string ExamenSeul::libelle(std::size_t indice) const {
  assert(indice == 0);
  return "Examen";
}

ControleContinuEtExamen::ControleContinuEtExamen(
    double poidsControleContinu)
    : poidsControleContinu_{poidsControleContinu} {
  if (!(poidsControleContinu_ > 0.0 && poidsControleContinu_ < 1.0)) {
    throw std::invalid_argument(
        "Le poids du controle continu doit etre entre 0 et 1");
  }
}

std::string ControleContinuEtExamen::description() const {
  const int pourcentageCC =
      static_cast<int>(poidsControleContinu_ * 100.0);
  const int pourcentageExamen = 100 - pourcentageCC;

  return std::format(
      "Contrôle continu {} % + examen {} %",
      pourcentageCC, pourcentageExamen);
}

std::unique_ptr<ModeEvaluation>
ControleContinuEtExamen::cloner() const {
  return std::make_unique<ControleContinuEtExamen>(*this);
}

double ControleContinuEtExamen::calculer(
    std::span<const Note> epreuves) const {
  return epreuves[0].valeur() * poidsControleContinu_ +
         epreuves[1].valeur() * (1.0 - poidsControleContinu_);
}

std::string ControleContinuEtExamen::libelle(std::size_t indice) const {
  constexpr std::array<std::string_view, 2> libelles{
      "Contrôle continu", "Examen"};

  assert(indice < libelles.size());
  return std::string{libelles[indice]};
}

MoyenneDesDevoirs::MoyenneDesDevoirs(int nombreDevoirs)
    : nombreDevoirs_{nombreDevoirs >= 2
                         ? static_cast<std::size_t>(nombreDevoirs)
                         : 0} {
  if (nombreDevoirs_ < 2) {
    throw std::invalid_argument(
        "Il faut au moins deux devoirs");
  }
}

std::string MoyenneDesDevoirs::description() const {
  return std::format("Moyenne de {} devoirs", nombreDevoirs_);
}

std::unique_ptr<ModeEvaluation> MoyenneDesDevoirs::cloner() const {
  return std::make_unique<MoyenneDesDevoirs>(*this);
}

double MoyenneDesDevoirs::calculer(
    std::span<const Note> epreuves) const {
  const double total = std::accumulate(
      epreuves.begin(), epreuves.end(), 0.0,
      [](double somme, const Note& note) {
        return somme + note.valeur();
      });

  return total / static_cast<double>(epreuves.size());
}

std::string MoyenneDesDevoirs::libelle(std::size_t indice) const {
  assert(indice < nombreDevoirs_);
  return std::format("Devoir {}", indice + 1);
}

} // namespace uin
