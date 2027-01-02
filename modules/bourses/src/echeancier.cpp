#include "uincampus/echeancier.hpp"
#include <string>

namespace uin::bourses {

Echeancier::Echeancier(Francs total, int nombreMois) : total_{total} {
    if (total <= 0 || nombreMois < 1 || nombreMois > 12 || total < nombreMois) {
        throw std::invalid_argument("Échéancier invalide");
    }
    const Francs part = total / nombreMois;
    const Francs surplus = total % nombreMois;   // francs restant à répartir
    for (int mois = 1; mois <= nombreMois; ++mois) {
        versements_.push_back({mois, part + (mois <= surplus ? 1 : 0), false});
    }
}

void Echeancier::payer(int mois) {
    if (mois < 1 || static_cast<std::size_t>(mois) > versements_.size()) {
        throw ErreurVersement("Mois inexistant : " + std::to_string(mois));
    }
    Versement& v = versements_[static_cast<std::size_t>(mois - 1)];
    if (v.paye) {
        throw ErreurVersement("Mois déjà payé : " + std::to_string(mois));
    }
    v.paye = true;
}

Francs Echeancier::totalPaye() const {
    Francs somme = 0;
    for (const Versement& v : versements_) {
        if (v.paye) {
            somme += v.montant;
        }
    }
    return somme;
}

std::ostream& operator<<(std::ostream& flux, const Echeancier& e) {
    for (const Versement& v : e.versements()) {
        flux << "Mois " << v.mois << " : " << v.montant << " F, "
             << (v.paye ? "payé" : "prévu") << '\n';
    }
    return flux;
}

} // namespace uin::bourses
