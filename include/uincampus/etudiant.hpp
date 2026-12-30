#pragma once

#include "uincampus/note.hpp"
#include "uincampus/personne.hpp"
#include "uincampus/ue.hpp"

#include <initializer_list>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace uin {

struct Identite {
  std::string matricule;
  std::string nom;
  std::string prenom;
};

struct ResultatUE {
  std::shared_ptr<const UE> ue;
  Note note;
};

class Etudiant : public Personne {
public:
  explicit Etudiant(Identite identite);

  Etudiant(Identite identite, std::initializer_list<ResultatUE> resultats);

  [[nodiscard]] const std::string &matricule() const;

  [[nodiscard]] std::string_view statut() const override {
    return "Étudiant";
  }

  void enregistrerResultat(std::shared_ptr<const UE> ue, Note note);

  [[nodiscard]] const std::vector<ResultatUE> &resultats() const;

  [[nodiscard]] bool aDesResultats() const;

  [[nodiscard]] double moyenne() const;

  [[nodiscard]] int creditsObtenus() const;

  [[nodiscard]] int creditsInscrits() const;

  [[nodiscard]] Mention mention() const;

private:
  std::string matricule_;
  std::vector<ResultatUE> resultats_;
};

} // namespace uin
