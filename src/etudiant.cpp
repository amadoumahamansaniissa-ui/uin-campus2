#include "uincampus/etudiant.hpp"

#include "uincampus/calculs.hpp"
#include "uincampus/regles.hpp"

#include <algorithm>
#include <cassert>
#include <format>
#include <stdexcept>
#include <utility>
#include <vector>

namespace uin {

Etudiant::Etudiant(std::string matricule, std::string nom, std::string prenom)
    : matricule_{std::move(matricule)}, nom_{std::move(nom)},
      prenom_{std::move(prenom)} {
  if (matricule_.empty() || nom_.empty() || prenom_.empty()) {
    throw std::invalid_argument(
        "Le matricule, le nom et le prenom sont obligatoires.");
  }
}

const std::string &Etudiant::matricule() const { return matricule_; }

const std::string &Etudiant::nom() const { return nom_; }

const std::string &Etudiant::prenom() const { return prenom_; }

std::string Etudiant::nomComplet() const {
  return std::format("{} {}", prenom_, nom_);
}

void Etudiant::enregistrerResultat(const UE &ue, Note note) {
  const auto resultat =
      std::ranges::find_if(resultats_, [&ue](const ResultatUE &element) {
        return element.ue.code() == ue.code();
      });
  if (resultat != resultats_.end()) {
    resultat->note = std::move(note);
  } else {
    resultats_.push_back(ResultatUE{ue, std::move(note)});
  }
}

const std::vector<ResultatUE> &Etudiant::resultats() const {
  return resultats_;
}

bool Etudiant::aDesResultats() const { return !resultats_.empty(); }

double Etudiant::moyenne() const {
  assert(aDesResultats());

  std::vector<double> notes;
  std::vector<double> coefficients;

  notes.reserve(resultats_.size());
  coefficients.reserve(resultats_.size());

  for (const ResultatUE &resultat : resultats_) {
    notes.push_back(resultat.note.valeur());
    coefficients.push_back(resultat.ue.coefficient());
  }

  return uin::moyenne(notes, coefficients);
}

int Etudiant::creditsObtenus() const {
  int total{};

  for (const ResultatUE &resultat : resultats_) {
    if (resultat.note.estValidante()) {
      total += resultat.ue.credits();
    }
  }

  return total;
}

int Etudiant::creditsInscrits() const {
  int total{};

  for (const ResultatUE &resultat : resultats_) {
    total += resultat.ue.credits();
  }

  return total;
}

Mention Etudiant::mention() const {
  assert(aDesResultats());

  return mentionPour(moyenne());
}

} // namespace uin
