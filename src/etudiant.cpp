#include "uincampus/etudiant.hpp"

#include "uincampus/calculs.hpp"
#include "uincampus/regles.hpp"

#include <algorithm>
#include <cassert>
#include <stdexcept>
#include <utility>
#include <vector>

namespace uin {

Etudiant::Etudiant(Identite identite)
    : Personne(EtatCivil{.nom = std::move(identite.nom),
                         .prenom = std::move(identite.prenom)}),
      matricule_{std::move(identite.matricule)} {
  if (matricule_.empty()) {
    throw std::invalid_argument("Étudiant : le matricule est obligatoire");
  }

  verifierNonVide(nom(), "Le nom");
  verifierNonVide(prenom(), "Le prénom");
}

Etudiant::Etudiant(Identite identite,
                   std::initializer_list<ResultatUE> resultats)
    : Etudiant(std::move(identite)) {
  for (const auto &[ue, note] : resultats) {
    enregistrerResultat(ue, note);
  }
}

const std::string &Etudiant::matricule() const {
  return matricule_;
}

void Etudiant::enregistrerResultat(std::shared_ptr<const UE> ue, Note note) {
  if (!ue) {
    throw std::invalid_argument("Impossible d'enregistrer une UE nulle.");
  }

  const auto resultat =
      std::ranges::find_if(resultats_, [&ue](const ResultatUE &element) {
        return element.ue->code() == ue->code();
      });

  if (resultat != resultats_.end()) {
    resultat->note = std::move(note);
  } else {
    resultats_.push_back(ResultatUE{std::move(ue), std::move(note)});
  }
}

const std::vector<ResultatUE> &Etudiant::resultats() const {
  return resultats_;
}

bool Etudiant::aDesResultats() const {
  return !resultats_.empty();
}

double Etudiant::moyenne() const {
  assert(aDesResultats());

  std::vector<double> notes;
  std::vector<double> coefficients;

  notes.reserve(resultats_.size());
  coefficients.reserve(resultats_.size());

  for (const ResultatUE &resultat : resultats_) {
    notes.push_back(resultat.note.valeur());
    coefficients.push_back(resultat.ue->coefficient());
  }

  return uin::moyenne(notes, coefficients);
}

int Etudiant::creditsObtenus() const {
  int total{};

  for (const ResultatUE &resultat : resultats_) {
    if (resultat.note.estValidante()) {
      total += resultat.ue->credits();
    }
  }

  return total;
}

int Etudiant::creditsInscrits() const {
  int total{};

  for (const ResultatUE &resultat : resultats_) {
    total += resultat.ue->credits();
  }

  return total;
}

Mention Etudiant::mention() const {
  assert(aDesResultats());

  return mentionPour(moyenne());
}

} // namespace uin
