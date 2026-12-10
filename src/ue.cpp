#include "uincampus/ue.hpp"

#include <format>
#include <stdexcept>
#include <utility>

namespace uin {
UE::UE(std::string code, std::string intitule, int credits)
    : UE(std::move(code), std::move(intitule), credits,
         static_cast<double>(credits)) {}
UE::UE(std::string code, std::string intitule, int credits, double coefficient)
    : code_{std::move(code)}, intitule_{std::move(intitule)}, credits_{credits},
      coefficient_{coefficient} {
  if (code_.empty()) {
    throw std::invalid_argument("Le code de l'UE est obligatoire.");
  }

  if (intitule_.empty()) {
    throw std::invalid_argument("L'intitule de l'UE est obligatoire.");
  }

  if (credits_ <= 0) {
    throw std::invalid_argument(
        std::format("Nombre de credits invalide : {}.", credits_));
  }

  if (!(coefficient_ > 0.0)) {
    throw std::invalid_argument(
        std::format("Coefficient invalide : {}.", coefficient_));
  }
}

const std::string &UE::code() const { return code_; }

const std::string &UE::intitule() const { return intitule_; }

int UE::credits() const { return credits_; }

double UE::coefficient() const { return coefficient_; }

} // namespace uin
