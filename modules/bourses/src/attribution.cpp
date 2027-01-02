#include "uincampus/attribution.hpp"
#include <algorithm>
#include <set>
#include <stdexcept>

namespace uin::bourses {

std::vector<Attribution> attribuer(std::vector<Postulant> candidats,
                                   Francs budget, Francs montantBourse) {
    if (budget < 0 || montantBourse <= 0) {
        throw std::invalid_argument("Budget ou montant invalide");
    }
    std::set<std::string> vus;
    for (const Postulant& c : candidats) {
        if (c.matricule.empty() || !(c.moyenne >= 0.0 && c.moyenne <= 20.0)) {
            throw std::invalid_argument("Postulant invalide : " + c.matricule);
        }
        if (!vus.insert(c.matricule).second) {
            throw std::invalid_argument("Matricule en double : " + c.matricule);
        }
    }

    // Meilleure moyenne d'abord ; à égalité, plus petit matricule d'abord
    std::ranges::sort(candidats, [](const Postulant& a, const Postulant& b) {
        if (a.moyenne != b.moyenne) {
            return a.moyenne > b.moyenne;
        }
        return a.matricule < b.matricule;
    });

    std::vector<Attribution> resultats;
    Francs reste = budget;
    for (const Postulant& c : candidats) {
        const bool accordee = reste >= montantBourse;
        if (accordee) {
            reste -= montantBourse;
        }
        resultats.push_back({c.matricule, c.moyenne, accordee, accordee ? montantBourse : 0});
    }
    return resultats;
}

std::ostream& operator<<(std::ostream& flux, const Attribution& a) {
    return flux << a.matricule << " (" << a.moyenne << ") : "
                << (a.accordee ? "accordée, " : "refusée, ") << a.montant << " F";
}

} // namespace uin::bourses
