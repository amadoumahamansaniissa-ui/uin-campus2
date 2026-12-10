#pragma once

#include "uincampus/note.hpp"
#include "uincampus/ue.hpp"

#include <initializer_list>
#include <string>
#include <vector>

namespace uin {

struct Identite {
  std::string matricule;
  std::string nom;
  std::string prenom;
};

struct ResultatUE {
  UE ue;
  Note note;
};

class Etudiant {
public:
  explicit Etudiant(Identite identite);

  Etudiant(Identite identite, std::initializer_list<ResultatUE> resultats);

  [[nodiscard]] const std::string &matricule() const;

  [[nodiscard]] const std::string &nom() const;

  [[nodiscard]] const std::string &prenom() const;

  [[nodiscard]] std::string nomComplet() const;

  void enregistrerResultat(const UE &ue, Note note);

  [[nodiscard]] const std::vector<ResultatUE> &resultats() const;

  [[nodiscard]] bool aDesResultats() const;

  [[nodiscard]] double moyenne() const;

  [[nodiscard]] int creditsObtenus() const;

  [[nodiscard]] int creditsInscrits() const;

  [[nodiscard]] Mention mention() const;

private:
  Identite identite_;
  std::vector<ResultatUE> resultats_;
};

} // namespace uin
