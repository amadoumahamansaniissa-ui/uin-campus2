#include "notificateur.hpp"

#include <algorithm>
#include <format>
#include <print>
#include <ranges>
#include <stdexcept>

namespace tp13 {

void Notificateur::envoyer(
    std::string_view destinataire,
    std::string_view message) {

    if (message.empty()) {
        throw std::invalid_argument("Message vide");
    }

    if (!destinataireValide(destinataire)) {
        throw std::invalid_argument(
            std::format(
                "Destinataire invalide pour {} : {}",
                canal(),
                destinataire));
    }

    transmettre(destinataire, message);
    ++nombreEnvois_;
}

bool NotificateurSMS::destinataireValide(
    std::string_view destinataire) const {

    constexpr std::string_view indicatif = "+227";
    constexpr std::size_t longueurNumero = 8;

    if (destinataire.size() != indicatif.size() + longueurNumero ||
        !destinataire.starts_with(indicatif)) {
        return false;
    }

    const auto chiffres = destinataire.substr(indicatif.size());

    return std::ranges::all_of(chiffres, [](char caractere) {
        return caractere >= '0' && caractere <= '9';
    });
}

void NotificateurSMS::transmettre(
    std::string_view destinataire,
    std::string_view message) {

    std::println(
        "[SMS -> {}] {}",
        destinataire,
        message.substr(0, longueurMax_));
}

bool NotificateurCourriel::destinataireValide(
    std::string_view destinataire) const {

    const auto positionArobase = destinataire.find('@');

    if (positionArobase == std::string_view::npos ||
        positionArobase == 0) {
        return false;
    }

    const auto positionPoint = destinataire.find('.', positionArobase + 1);

    return positionPoint != std::string_view::npos &&
           positionPoint > positionArobase + 1 &&
           positionPoint + 1 < destinataire.size();
}

void NotificateurCourriel::transmettre(
    std::string_view destinataire,
    std::string_view message) {

    std::println(
        "[Courriel -> {}] {}",
        destinataire,
        message);

    dernierDestinataire_ = destinataire;
}

bool NotificateurCourriel::accuseRecu(
    std::string_view destinataire) const {

    return destinataire == dernierDestinataire_;
}

} // namespace tp13
