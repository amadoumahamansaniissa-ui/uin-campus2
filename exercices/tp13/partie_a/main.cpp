#include "notificateur.hpp"

#include <format>
#include <iostream>
#include <memory>
#include <print>
#include <stdexcept>
#include <string>
#include <vector>

int main() {
    using namespace tp13;

    std::vector<std::unique_ptr<Notificateur>> notificateurs;

    notificateurs.push_back(std::make_unique<NotificateurSMS>());
    notificateurs.push_back(std::make_unique<NotificateurCourriel>());

    const std::string message = "Vos résultats sont disponibles.";

    std::println("===== TP13.21 : NOTIFICATIONS =====");

    for (const auto& notificateur : notificateurs) {
        try {
            if (notificateur->canal() == "SMS") {
                notificateur->envoyer("+22791324328", message);
            } else {
                notificateur->envoyer("etudiant@uin.ne", message);
            }
        } catch (const std::invalid_argument& erreur) {
            std::println("Erreur : {}", erreur.what());
        }
    }

    std::println("\n===== TEST DES DESTINATAIRES INVALIDES =====");

    try {
        notificateurs[0]->envoyer("91324328", message);
    } catch (const std::invalid_argument& erreur) {
        std::println("SMS refusé : {}", erreur.what());
    }

    try {
        notificateurs[1]->envoyer("adresse-invalide", message);
    } catch (const std::invalid_argument& erreur) {
        std::println("Courriel refusé : {}", erreur.what());
    }

    std::println("\n===== STATISTIQUES =====");

    for (const auto& notificateur : notificateurs) {
        std::println(
            "{} : {} envoi(s)",
            notificateur->canal(),
            notificateur->nombreEnvois());
    }

    std::println("\n===== ACCUSES DE RECEPTION =====");

    for (const auto& notificateur : notificateurs) {
        const auto* avecAccuse =
            dynamic_cast<const AvecAccuseReception*>(notificateur.get());

        if (avecAccuse != nullptr) {
            std::println(
                "Accusé courriel : {}",
                avecAccuse->accuseRecu("etudiant@uin.ne")
                    ? "reçu"
                    : "non reçu");
        } else {
            std::println(
                "{} : accusé de réception non pris en charge",
                notificateur->canal());
        }
    }

    return 0;
}
