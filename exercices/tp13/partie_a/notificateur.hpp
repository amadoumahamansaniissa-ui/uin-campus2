#ifndef UINCAMPUS_TP13_NOTIFICATEUR_HPP
#define UINCAMPUS_TP13_NOTIFICATEUR_HPP

#include <cstddef>
#include <string>
#include <string_view>

namespace tp13 {

class Notificateur {
public:
    virtual ~Notificateur() = default;

    void envoyer(std::string_view destinataire, std::string_view message);

    [[nodiscard]] std::size_t nombreEnvois() const noexcept {
        return nombreEnvois_;
    }

    [[nodiscard]] virtual std::string_view canal() const noexcept = 0;

protected:
    Notificateur() = default;
    Notificateur(const Notificateur&) = default;
    Notificateur& operator=(const Notificateur&) = default;
    Notificateur(Notificateur&&) noexcept = default;
    Notificateur& operator=(Notificateur&&) noexcept = default;

private:
    [[nodiscard]] virtual bool destinataireValide(
        std::string_view destinataire) const = 0;

    virtual void transmettre(
        std::string_view destinataire,
        std::string_view message) = 0;

    std::size_t nombreEnvois_{0};
};

class NotificateurSMS final : public Notificateur {
public:
    [[nodiscard]] std::string_view canal() const noexcept override {
        return "SMS";
    }

private:
    [[nodiscard]] bool destinataireValide(
        std::string_view destinataire) const override;

    void transmettre(
        std::string_view destinataire,
        std::string_view message) override;

    static constexpr std::size_t longueurMax_{160};
};

class AvecAccuseReception {
public:
    virtual ~AvecAccuseReception() = default;

    [[nodiscard]] virtual bool accuseRecu(
        std::string_view destinataire) const = 0;
};

class NotificateurCourriel final
    : public Notificateur,
      public AvecAccuseReception {
public:
    [[nodiscard]] std::string_view canal() const noexcept override {
        return "courriel";
    }

    [[nodiscard]] bool accuseRecu(
        std::string_view destinataire) const override;

private:
    [[nodiscard]] bool destinataireValide(
        std::string_view destinataire) const override;

    void transmettre(
        std::string_view destinataire,
        std::string_view message) override;

    std::string dernierDestinataire_;
};

} // namespace tp13

#endif
