#include "uincampus/bourses.hpp"

#include <chrono>
#include <filesystem>
#include <iostream>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace {

void exiger(bool condition, const std::string& message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

uin::Etudiant construireEtudiant(
    const std::string& matricule,
    double note,
    int credits
) {
    auto ue = std::make_shared<const uin::UE>(
        "UE-TEST",
        "UE de test",
        credits,
        1.0
    );

    return uin::Etudiant{
        uin::Identite{matricule, "TEST", "ETUDIANT"},
        {{ue, uin::Note{note}}}
    };
}

uin::bourses::EvaluationEligibilite evaluer(
    std::vector<uin::bourses::Critere> criteres,
    double note = 14.0,
    int credits = 30,
    std::optional<double> revenu = std::nullopt,
    std::vector<uin::bourses::Justificatif> justificatifs = {}
) {
    constexpr const char* matricule = "TEST-001";

    std::vector<uin::Etudiant> etudiants;
    etudiants.push_back(construireEtudiant(matricule, note, credits));

    uin::bourses::GestionBourses gestion;

    gestion.ajouterProgramme(uin::bourses::Programme{
        "PROG-TEST",
        "Programme de test",
        uin::bourses::TypeProgramme::Excellence,
        50000,
        std::move(criteres),
        true
    });

    gestion.ajouterCandidature(uin::bourses::Candidature{
        "CAND-TEST",
        matricule,
        "PROG-TEST",
        uin::bourses::SituationSociale{revenu},
        std::move(justificatifs)
    }, etudiants);

    return gestion.evaluer("CAND-TEST", etudiants);
}

uin::bourses::Critere critereMoyenne() {
    return {
        uin::bourses::TypeCritere::MoyenneMinimale,
        14.0,
        "Moyenne minimale de 14/20",
        ""
    };
}

uin::bourses::Critere critereCredits() {
    return {
        uin::bourses::TypeCritere::CreditsMinimaux,
        30.0,
        "Minimum de 30 crédits",
        ""
    };
}

void testerMoyenneExacte() {
    const auto resultat = evaluer({critereMoyenne()}, 14.0);

    exiger(resultat.eligible,
           "Une moyenne exactement égale à 14 doit être acceptée.");
    exiger(resultat.criteres.size() == 1,
           "Le résultat doit contenir un critère.");
    exiger(resultat.criteres[0].satisfait,
           "Le critère de moyenne doit être satisfait.");
}

void testerMoyenneInsuffisante() {
    const auto resultat = evaluer({critereMoyenne()}, 13.99);

    exiger(!resultat.eligible,
           "Une moyenne inférieure à 14 doit être refusée.");
    exiger(!resultat.criteres[0].satisfait,
           "Le critère de moyenne doit être non satisfait.");
}

void testerCredits() {
    const auto suffisant = evaluer({critereCredits()}, 14.0, 30);
    const auto insuffisant = evaluer({critereCredits()}, 14.0, 29);

    exiger(suffisant.eligible,
           "30 crédits doivent satisfaire le seuil de 30.");
    exiger(!insuffisant.eligible,
           "29 crédits ne doivent pas satisfaire le seuil de 30.");
}

void testerRevenuFamilial() {
    const uin::bourses::Critere critere{
        uin::bourses::TypeCritere::RevenuFamilialMaximal,
        100000.0,
        "Revenu familial maximal de 100000",
        ""
    };

    const auto egal = evaluer({critere}, 14.0, 30, 100000.0);
    const auto superieur = evaluer({critere}, 14.0, 30, 100001.0);
    const auto absent = evaluer({critere}, 14.0, 30);

    exiger(egal.eligible,
           "Un revenu égal au plafond doit être accepté.");
    exiger(!superieur.eligible,
           "Un revenu supérieur au plafond doit être refusé.");
    exiger(!absent.eligible,
           "Un revenu non renseigné doit être refusé.");
}

void testerJustificatifObligatoire() {
    const uin::bourses::Critere critere{
        uin::bourses::TypeCritere::JustificatifObligatoire,
        0.0,
        "Certificat de résidence obligatoire",
        "Certificat de résidence"
    };

    const auto present = evaluer(
        {critere},
        14.0,
        30,
        std::nullopt,
        {{"Certificat de résidence", "REF-001", true}}
    );

    const auto absent = evaluer({critere});

    const auto nonDeclare = evaluer(
        {critere},
        14.0,
        30,
        std::nullopt,
        {{"Certificat de résidence", "REF-001", false}}
    );

    exiger(present.eligible,
           "Un justificatif déclaré doit satisfaire le critère.");
    exiger(!absent.eligible,
           "Un justificatif absent doit faire échouer le critère.");
    exiger(!nonDeclare.eligible,
           "Un justificatif non déclaré doit faire échouer le critère.");
}

void testerInscriptionAdministrative() {
    const uin::bourses::Critere critere{
        uin::bourses::TypeCritere::InscriptionAdministrative,
        0.0,
        "Inscription administrative obligatoire",
        ""
    };

    const auto presente = evaluer(
        {critere},
        14.0,
        30,
        std::nullopt,
        {{"Inscription administrative", "REF-002", true}}
    );

    const auto absente = evaluer({critere});

    exiger(presente.eligible,
           "Une inscription administrative déclarée doit être acceptée.");
    exiger(!absente.eligible,
           "Une inscription administrative absente doit être refusée.");
}

void testerListeCriteresNonSatisfaits() {
    const uin::bourses::Critere revenu{
        uin::bourses::TypeCritere::RevenuFamilialMaximal,
        100000.0,
        "Revenu familial maximal",
        ""
    };

    const uin::bourses::Critere justificatif{
        uin::bourses::TypeCritere::JustificatifObligatoire,
        0.0,
        "Certificat obligatoire",
        "Certificat de résidence"
    };

    const auto resultat = evaluer(
        {
            critereMoyenne(),
            critereCredits(),
            revenu,
            justificatif
        },
        13.0,
        29,
        120000.0
    );

    exiger(!resultat.eligible,
           "La candidature doit être non éligible.");
    exiger(resultat.criteres.size() == 4,
           "Les quatre critères doivent être évalués.");

    int nonSatisfaits = 0;

    for (const auto& critere : resultat.criteres) {
        if (!critere.satisfait) {
            ++nonSatisfaits;
            exiger(!critere.explication.empty(),
                   "Chaque critère non satisfait doit avoir une explication.");
        }
    }

    exiger(nonSatisfaits == 4,
           "Les quatre critères doivent être signalés comme non satisfaits.");
}

void testerSauvegardeRechargementJSON() {
    using namespace uin::bourses;

    const auto identifiantUnique =
        std::chrono::steady_clock::now()
            .time_since_epoch()
            .count();

    const std::filesystem::path fichier =
        std::filesystem::temp_directory_path()
        / ("uin-campus-bourses-test-"
           + std::to_string(identifiantUnique)
           + ".json");

    struct NettoyageFichier {
        std::filesystem::path chemin;

        ~NettoyageFichier() {
            std::error_code erreur;
            std::filesystem::remove(chemin, erreur);
        }
    };

    const NettoyageFichier nettoyage{fichier};

    std::vector<uin::Etudiant> etudiants;
    etudiants.push_back(
        construireEtudiant("TEST-ROUNDTRIP", 15.0, 30)
    );

    GestionBourses originale;

    Programme programme{
        "PROG-ROUNDTRIP",
        "Programme de vérification JSON",
        TypeProgramme::Social,
        75000,
        {
            {
                TypeCritere::MoyenneMinimale,
                14.0,
                "Moyenne minimale",
                ""
            },
            {
                TypeCritere::CreditsMinimaux,
                30.0,
                "Crédits minimaux",
                ""
            },
            {
                TypeCritere::RevenuFamilialMaximal,
                100000.0,
                "Revenu familial maximal",
                ""
            },
            {
                TypeCritere::JustificatifObligatoire,
                0.0,
                "Certificat de résidence obligatoire",
                "Certificat de résidence"
            },
            {
                TypeCritere::InscriptionAdministrative,
                0.0,
                "Inscription administrative obligatoire",
                ""
            }
        },
        true
    };

    originale.ajouterProgramme(programme);

    originale.ajouterCandidature(
        Candidature{
            "CAND-ROUNDTRIP",
            "TEST-ROUNDTRIP",
            "PROG-ROUNDTRIP",
            SituationSociale{85000.0},
            {
                {"Certificat de résidence", "REF-ROUND-001", true},
                {"Inscription administrative", "REF-ROUND-002", true}
            }
        },
        etudiants
    );

    originale.sauvegarder(fichier);

    exiger(
        std::filesystem::exists(fichier),
        "Le fichier JSON de test doit être créé."
    );

    GestionBourses rechargee;
    rechargee.charger(fichier, etudiants);

    exiger(
        rechargee.programmes().size() == 1,
        "Le programme doit être rechargé."
    );

    exiger(
        rechargee.candidatures().size() == 1,
        "La candidature doit être rechargée."
    );

    const Programme& programmeRecharge =
        rechargee.programmes().front();

    exiger(
        programmeRecharge.identifiant == "PROG-ROUNDTRIP",
        "L'identifiant du programme doit être conservé."
    );

    exiger(
        programmeRecharge.nom == "Programme de vérification JSON",
        "Le nom du programme doit être conservé."
    );

    exiger(
        programmeRecharge.type == TypeProgramme::Social,
        "Le type du programme doit être conservé."
    );

    exiger(
        programmeRecharge.montant == 75000,
        "Le montant du programme doit être conservé."
    );

    exiger(
        programmeRecharge.actif,
        "L'état actif du programme doit être conservé."
    );

    exiger(
        programmeRecharge.criteres.size() == 5,
        "Les cinq critères doivent être rechargés."
    );

    exiger(
        programmeRecharge.criteres[0].seuil == 14.0,
        "Le seuil de moyenne doit être conservé."
    );

    exiger(
        programmeRecharge.criteres[1].seuil == 30.0,
        "Le seuil de crédits doit être conservé."
    );

    exiger(
        programmeRecharge.criteres[2].seuil == 100000.0,
        "Le seuil de revenu doit être conservé."
    );

    exiger(
        programmeRecharge.criteres[3].justificatifRequis
            == "Certificat de résidence",
        "Le justificatif requis doit être conservé."
    );

    const Candidature& candidatureRecharge =
        rechargee.candidatures().front();

    exiger(
        candidatureRecharge.identifiant == "CAND-ROUNDTRIP",
        "L'identifiant de candidature doit être conservé."
    );

    exiger(
        candidatureRecharge.matriculeEtudiant == "TEST-ROUNDTRIP",
        "Le matricule étudiant doit être conservé."
    );

    exiger(
        candidatureRecharge.identifiantProgramme == "PROG-ROUNDTRIP",
        "Le programme associé doit être conservé."
    );

    exiger(
        candidatureRecharge.situationSociale.revenuFamilialMensuel
            == std::optional<double>{85000.0},
        "Le revenu familial doit être conservé."
    );

    exiger(
        candidatureRecharge.justificatifs.size() == 2,
        "Les deux justificatifs doivent être rechargés."
    );

    exiger(
        candidatureRecharge.justificatifs[0].reference == "REF-ROUND-001",
        "La référence du premier justificatif doit être conservée."
    );

    exiger(
        candidatureRecharge.justificatifs[0].declare,
        "L'état de déclaration du premier justificatif doit être conservé."
    );

    const EvaluationEligibilite resultat =
        rechargee.evaluer("CAND-ROUNDTRIP", etudiants);

    exiger(
        resultat.eligible,
        "La candidature doit rester éligible après rechargement."
    );

    exiger(
        resultat.criteres.size() == 5,
        "Les cinq critères doivent être évalués après rechargement."
    );
}

} // namespace

int main() {
    try {
        testerMoyenneExacte();
        testerMoyenneInsuffisante();
        testerCredits();
        testerRevenuFamilial();
        testerJustificatifObligatoire();
        testerInscriptionAdministrative();
        testerListeCriteresNonSatisfaits();
        testerSauvegardeRechargementJSON();

        std::cout
            << "Tous les tests BRS-03 et JSON sont réussis.\n";

        return 0;
    } catch (const std::exception& erreur) {
        std::cerr
            << "ÉCHEC BRS-03 : "
            << erreur.what()
            << '\n';

        return 1;
    }
}
