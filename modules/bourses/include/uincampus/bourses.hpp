#pragma once

#include "uincampus/etudiant.hpp"

#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace uin::bourses {

enum class TypeProgramme {
    Excellence,
    Social,
    Urgence
};

enum class TypeCritere {
    MoyenneMinimale,
    CreditsMinimaux,
    RevenuFamilialMaximal,
    JustificatifObligatoire,
    InscriptionAdministrative
};

struct Critere {
    TypeCritere type;
    double seuil{0.0};
    std::string description;
    std::string justificatifRequis;
};

struct Programme {
    std::string identifiant;
    std::string nom;
    TypeProgramme type{TypeProgramme::Social};
    std::int64_t montant{0};
    std::vector<Critere> criteres;
    bool actif{true};
};

struct Justificatif {
    std::string type;
    std::string reference;
    bool declare{false};
};

struct SituationSociale {
    std::optional<double> revenuFamilialMensuel;
};

struct Candidature {
    std::string identifiant;
    std::string matriculeEtudiant;
    std::string identifiantProgramme;
    SituationSociale situationSociale;
    std::vector<Justificatif> justificatifs;
};

struct ResultatCritere {
    std::string description;
    bool satisfait{false};
    std::string explication;
};

struct EvaluationEligibilite {
    std::string identifiantCandidature;
    std::string matriculeEtudiant;
    bool eligible{false};
    std::vector<ResultatCritere> criteres;
};

class GestionBourses {
public:
    void ajouterProgramme(Programme programme);

    void ajouterCandidature(
        Candidature candidature,
        const std::vector<Etudiant>& etudiants
    );

    void charger(
        const std::filesystem::path& fichier,
        const std::vector<Etudiant>& etudiants
    );

    void sauvegarder(
        const std::filesystem::path& fichier
    ) const;

    [[nodiscard]] EvaluationEligibilite evaluer(
        std::string_view identifiant,
        const std::vector<Etudiant>& etudiants
    ) const;

    [[nodiscard]] const std::vector<Programme>&
    programmes() const noexcept;

    [[nodiscard]] const std::vector<Candidature>&
    candidatures() const noexcept;

private:
    [[nodiscard]] const Programme*
    trouverProgramme(std::string_view identifiant) const noexcept;

    [[nodiscard]] const Candidature*
    trouverCandidature(std::string_view identifiant) const noexcept;

    std::vector<Programme> programmes_;
    std::vector<Candidature> candidatures_;
};

void executerMenu(std::vector<Etudiant>& etudiants);

} // namespace uin::bourses
