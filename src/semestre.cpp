
#include "uincampus/semestre.hpp"
#include "uincampus/erreurs.hpp"

#include <format>
#include <stdexcept>
#include <utility>

namespace uin {

Semestre::Semestre(std::string libelle)
    : libelle_{std::move(libelle)} {
  if (libelle_.empty()) {
    throw std::invalid_argument(
        "Le libelle du semestre est obligatoire.");
  }
}

const std::string &Semestre::libelle() const {
  return libelle_;
}

std::shared_ptr<const UE> Semestre::ajouterUE(UE ue) {
  if (chercher(ue.code())) {
    throw ConflitDonnees(
        std::format("L'UE {} existe deja dans ce semestre.", ue.code()));
  }

  auto nouvelleUE = std::make_shared<const UE>(std::move(ue));
  ues_.push_back(nouvelleUE);

  return nouvelleUE;
}

std::shared_ptr<const UE> Semestre::chercher(std::string_view code) const {
  for (const auto &ue : ues_) {
    if (ue->code() == code) {
      return ue;
    }
  }

  return nullptr;
}

std::span<const std::shared_ptr<const UE>> Semestre::ues() const {
  return ues_;
}

int Semestre::totalCredits() const {
  int total{};

  for (const auto &ue : ues_) {
    total += ue->credits();
  }

  return total;
}

} // namespace uin
