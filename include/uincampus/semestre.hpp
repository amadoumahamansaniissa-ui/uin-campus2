#pragma once

#include "uincampus/ue.hpp"

#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace uin {

class Semestre {
public:
  explicit Semestre(std::string libelle);

  [[nodiscard]] const std::string &libelle() const;

  [[nodiscard]] std::shared_ptr<const UE> ajouterUE(UE ue);

  [[nodiscard]] std::shared_ptr<const UE>
  chercher(std::string_view code) const;

  [[nodiscard]] std::span<const std::shared_ptr<const UE>> ues() const;

  [[nodiscard]] int totalCredits() const;

private:
  std::string libelle_;
  std::vector<std::shared_ptr<const UE>> ues_;
};

} // namespace uin
