#include "carte_campus.hpp"

#include <limits>
#include <stdexcept>
#include <utility>
// Constructeur
CarteCampus::CarteCampus(std::string numero, std::string matricule)
    : numero_{std::move(numero)},
      matricule_{std::move(matricule)}
{
    if (numero_.empty() || matricule_.empty()) {
        throw std::invalid_argument(
            "CarteCampus : numéro et matricule obligatoires"
        );
    }
}

// Vérification des opérations
void CarteCampus::verifierOperationPossible(std::int64_t montant) const
{
    if (bloquee_) {
        throw std::logic_error("Carte bloquée : opération impossible");
    }

    if (montant <= 0) {
        throw std::invalid_argument("Le montant doit être strictement positif");
    }
}

// Recharge de la carte
void CarteCampus::recharger(std::int64_t montant)
{
    verifierOperationPossible(montant);

    if (montant > std::numeric_limits<std::int64_t>::max() - solde_) {
        throw std::overflow_error("Depassement de capacite du solde");
    }

    solde_ += montant;

    historique_.push_back({
        TypeOperation::Recharge,
        montant,
        "Recharge",
        solde_
    });
}
bool CarteCampus::payer(std::int64_t montant, std::string_view libelle)
{
    verifierOperationPossible(montant);

    if (montant > solde_) {
        return false;
    }

    solde_ -= montant;

    historique_.push_back({
        TypeOperation::Paiement,
        montant,
        std::string{libelle},
        solde_
    });

    return true;
}
