#pragma once
#include "uincampus/attribution.hpp"
#include <cstddef>
#include <stdexcept>
#include <vector>

namespace uin::bourses {

// Exception métier : paiement impossible
class ErreurVersement : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

struct Versement {
    int mois;
    Francs montant;
    bool paye;
};

// Invariant : la somme des versements est égale au total
class Echeancier {
public:
    Echeancier(Francs total, int nombreMois);
    void payer(int mois);
    [[nodiscard]] Francs totalPaye() const;
    [[nodiscard]] Francs resteAPayer() const { return total_ - totalPaye(); }
    [[nodiscard]] const std::vector<Versement>& versements() const { return versements_; }

private:
    Francs total_;
    std::vector<Versement> versements_;
};

std::ostream& operator<<(std::ostream& flux, const Echeancier& e);

} // namespace uin::bourses
