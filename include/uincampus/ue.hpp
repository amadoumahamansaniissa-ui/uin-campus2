#pragma once

#include "uincampus/evaluation.hpp"
#include "uincampus/note.hpp"

#include <memory>
#include <span>
#include <string>

namespace uin {

class UE {
public:
  UE(std::string code, std::string intitule, int credits,
     double coefficient,
     std::shared_ptr<const ModeEvaluation> evaluation = nullptr);

  UE(std::string code, std::string intitule, int credits);

  [[nodiscard]] const std::string &code() const;
  [[nodiscard]] const std::string &intitule() const;
  [[nodiscard]] int credits() const;
  [[nodiscard]] double coefficient() const;

  [[nodiscard]] const ModeEvaluation &evaluation() const;

  [[nodiscard]] Note noteFinale(std::span<const Note> epreuves) const;

private:
  std::string code_;
  std::string intitule_;
  int credits_;
  double coefficient_;
  std::shared_ptr<const ModeEvaluation> evaluation_;
};

} // namespace uin
