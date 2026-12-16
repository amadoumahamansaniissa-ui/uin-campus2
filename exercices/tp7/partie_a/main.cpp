#include "carte_campus.hpp"

#include <exception>
#include <iostream>
#include <stdexcept>

int main()
{
    try {
        CarteCampus carte{"CAMPUS-001", "ETU-2026-001"};

        std::cout << "=== CARTE CAMPUS ===\n";
        std::cout << "Numero : " << carte.numero() << '\n';
        std::cout << "Matricule : " << carte.matricule() << '\n';

        std::cout << "\n=== TEST MONTANT NUL ===\n";

        try {
            carte.recharger(0);
        } catch (const std::invalid_argument& erreur) {
            std::cout << "Recharge refusee : "
                      << erreur.what() << '\n';
        }

        std::cout << "\n=== TEST MONTANT NEGATIF ===\n";

        try {
            static_cast<void>(carte.payer(-500, "Test"));
        } catch (const std::invalid_argument& erreur) {
            std::cout << "Paiement refuse : "
                      << erreur.what() << '\n';
        }

        carte.recharger(10000);
        std::cout << "\nRecharge de 10 000 FCFA effectuee.\n";

        if (carte.payer(2500, "Repas universitaire")) {
            std::cout << "Paiement de 2 500 FCFA accepte.\n";
        } else {
            std::cout << "Paiement refuse : solde insuffisant.\n";
        }

        std::cout << "\nSolde restant : "
                  << carte.solde() << " FCFA\n";

        std::cout << "\n=== TEST SOLDE INSUFFISANT ===\n";

        if (carte.payer(20000, "Achat ordinateur")) {
            std::cout << "Paiement accepte.\n";
        } else {
            std::cout << "Paiement refuse : solde insuffisant.\n";
        }

        std::cout << "Solde apres tentative : "
                  << carte.solde() << " FCFA\n";

        carte.bloquer();
        std::cout << "\nCarte bloquee.\n";

        std::cout << "\n=== TEST OPERATIONS SUR CARTE BLOQUEE ===\n";

        try {
            carte.recharger(1000);
        } catch (const std::logic_error& erreur) {
            std::cout << "Recharge refusee : "
                      << erreur.what() << '\n';
        }

        try {
            static_cast<void>(
                carte.payer(500, "Test carte bloquee")
            );
        } catch (const std::logic_error& erreur) {
            std::cout << "Paiement refuse : "
                      << erreur.what() << '\n';
        }

        carte.debloquer();
        std::cout << "Carte debloquee.\n";

        carte.recharger(5000);
        std::cout << "Nouvelle recharge de 5 000 FCFA effectuee.\n";

        std::cout << "\nSolde final : "
                  << carte.solde() << " FCFA\n";

        std::cout << "\n=== HISTORIQUE DES OPERATIONS ===\n";

        for (const Operation& operation : carte.historique()) {
            if (operation.type == TypeOperation::Recharge) {
                std::cout << "Recharge : ";
            } else {
                std::cout << "Paiement : ";
            }

            std::cout << operation.montant << " FCFA"
                      << " | " << operation.libelle
                      << " | Solde apres operation : "
                      << operation.soldeApres << " FCFA\n";
        }

    } catch (const std::exception& erreur) {
        std::cerr << "Erreur : " << erreur.what() << '\n';
        return 1;
    }

    return 0;
}
