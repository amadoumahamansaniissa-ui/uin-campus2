#pragma once
#include <ostream>
#include <string>
#include <vector>

namespace uin::bourses {

using Francs = long long;   // montants entiers en F CFA

// Une demande déjà jugée éligible (fournie par BRS-03)
struct Postulant {
    std::string matricule;
    double moyenne;
};

// Le résultat de l'attribution pour un candidat
struct Attribution {
    std::string matricule;
    double moyenne;
    bool accordee;
    Francs montant;         // 0 si refusée
};

std::vector<Attribution> attribuer(std::vector<Postulant> candidats,
                                   Francs budget, Francs montantBourse);

std::ostream& operator<<(std::ostream& flux, const Attribution& a);

} // namespace uin::bourses
