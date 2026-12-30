
#include "uincampus/persistence.hpp"

#include "uincampus/erreurs.hpp"

#include <nlohmann/json.hpp>

#include <fstream>
#include <memory>
#include <sstream>
#include <string>
#include <system_error>
#include <unordered_map>
#include <utility>

namespace uin {
namespace {

using Json = nlohmann::json;

Json serialiserEvaluation(const ModeEvaluation& evaluation) {
    if (dynamic_cast<const ExamenSeul*>(&evaluation)) {
        return {
            {"type", "examen_seul"}
        };
    }

    if (const auto* controle =
            dynamic_cast<const ControleContinuEtExamen*>(&evaluation)) {
        return {
            {"type", "controle_continu_examen"},
            {"poids", controle->poidsControleContinu()}
        };
    }

    if (const auto* devoirs =
            dynamic_cast<const MoyenneDesDevoirs*>(&evaluation)) {
        return {
            {"type", "moyenne_devoirs"},
            {"nombre", devoirs->nombreEpreuves()}
        };
    }

    throw FormatInvalide{"Mode d'évaluation non pris en charge"};
}

std::shared_ptr<const ModeEvaluation>
deserialiserEvaluation(const Json& json) {
    const std::string type = json.at("type").get<std::string>();

    if (type == "examen_seul") {
        return std::make_shared<ExamenSeul>();
    }

    if (type == "controle_continu_examen") {
        return std::make_shared<ControleContinuEtExamen>(
            json.at("poids").get<double>()
        );
    }

    if (type == "moyenne_devoirs") {
        return std::make_shared<MoyenneDesDevoirs>(
            json.at("nombre").get<int>()
        );
    }

    throw FormatInvalide{"Type d'évaluation inconnu : " + type};
}

std::string serialiserGrade(Grade grade) {
    switch (grade) {
    case Grade::Assistant:
        return "Assistant";
    case Grade::MaitreAssistant:
        return "MaitreAssistant";
    case Grade::MaitreDeConferences:
        return "MaitreDeConferences";
    case Grade::Professeur:
        return "Professeur";
    }

    throw FormatInvalide{"Grade inconnu"};
}

Grade deserialiserGrade(const std::string& grade) {
    if (grade == "Assistant") {
        return Grade::Assistant;
    }

    if (grade == "MaitreAssistant") {
        return Grade::MaitreAssistant;
    }

    if (grade == "MaitreDeConferences") {
        return Grade::MaitreDeConferences;
    }

    if (grade == "Professeur") {
        return Grade::Professeur;
    }

    throw FormatInvalide{"Grade inconnu : " + grade};
}

Json serialiserUE(const UE& ue) {
    return {
        {"code", ue.code()},
        {"intitule", ue.intitule()},
        {"credits", ue.credits()},
        {"coefficient", ue.coefficient()},
        {"evaluation", serialiserEvaluation(ue.evaluation())}
    };
}

Json serialiserEtudiant(const Etudiant& etudiant) {
    Json resultats = Json::array();

    for (const auto& resultat : etudiant.resultats()) {
        if (!resultat.ue) {
            throw FormatInvalide{"Résultat sans unité d'enseignement"};
        }

        resultats.push_back({
            {"code_ue", resultat.ue->code()},
            {"note", resultat.note.valeur()}
        });
    }

    return {
        {"matricule", etudiant.matricule()},
        {"nom", etudiant.nom()},
        {"prenom", etudiant.prenom()},
        {"resultats", std::move(resultats)}
    };
}

Json serialiserEnseignant(const Enseignant& enseignant) {
    return {
        {"nom", enseignant.nom()},
        {"prenom", enseignant.prenom()},
        {"grade", serialiserGrade(enseignant.grade())},
        {"specialite", enseignant.specialite()},
        {"ues", enseignant.uesAssurees()}
    };
}

Json serialiserAdministratif(const Administratif& administratif) {
    return {
        {"nom", administratif.nom()},
        {"prenom", administratif.prenom()},
        {"service", administratif.service()},
        {"fonction", administratif.fonction()}
    };
}

std::string protegerCSV(const std::string& valeur) {
    std::string resultat = "\"";

    for (const char caractere : valeur) {
        if (caractere == '"') {
            resultat += "\"\"";
        } else {
            resultat += caractere;
        }
    }

    resultat += '"';
    return resultat;
}

} // namespace

void Persistence::sauvegarderJSON(
    const DonneesUIN& donnees,
    const std::filesystem::path& fichier
) {
    const auto temporaire = fichier.string() + ".tmp";

    try {
        Json ues = Json::array();

        for (const auto& ue : donnees.semestre.ues()) {
            if (!ue) {
                throw FormatInvalide{"Unité d'enseignement invalide"};
            }

            ues.push_back(serialiserUE(*ue));
        }

        Json etudiants = Json::array();
        for (const auto& etudiant : donnees.etudiants) {
            etudiants.push_back(serialiserEtudiant(etudiant));
        }

        Json enseignants = Json::array();
        for (const auto& enseignant : donnees.enseignants) {
            enseignants.push_back(serialiserEnseignant(enseignant));
        }

        Json administratifs = Json::array();
        for (const auto& administratif : donnees.administratifs) {
            administratifs.push_back(
                serialiserAdministratif(administratif)
            );
        }

        const Json document = {
            {"version", VERSION_FORMAT},
            {
                "semestre",
                {
                    {"libelle", donnees.semestre.libelle()},
                    {"ues", std::move(ues)}
                }
            },
            {"etudiants", std::move(etudiants)},
            {"enseignants", std::move(enseignants)},
            {"administratifs", std::move(administratifs)}
        };

        {
            std::ofstream sortie(temporaire, std::ios::binary);

            if (!sortie) {
                throw ErreurFichier{
                    "Impossible de créer le fichier temporaire"
                };
            }

            sortie << document.dump(4) << '\n';
            sortie.flush();

            if (!sortie) {
                throw ErreurFichier{
                    "Erreur pendant l'écriture du fichier JSON"
                };
            }
        }

        std::error_code erreur;
        std::filesystem::rename(temporaire, fichier, erreur);

        if (erreur) {
            throw ErreurFichier{
                "Impossible de remplacer le fichier JSON : "
                + erreur.message()
            };
        }
    } catch (...) {
        std::error_code erreur;
        std::filesystem::remove(temporaire, erreur);
        throw;
    }
}

DonneesUIN Persistence::chargerJSON(
    const std::filesystem::path& fichier
) {
    std::ifstream entree(fichier, std::ios::binary);

    if (!entree) {
        throw ErreurFichier{
            "Impossible d'ouvrir le fichier : " + fichier.string()
        };
    }

    try {
        const Json document = Json::parse(entree);

        if (document.at("version").get<int>() != VERSION_FORMAT) {
            throw FormatInvalide{
                "Version du fichier JSON non prise en charge"
            };
        }

        const Json& jsonSemestre = document.at("semestre");

        Semestre semestre{
            jsonSemestre.at("libelle").get<std::string>()
        };

        std::unordered_map<std::string, std::shared_ptr<const UE>> ues;

        for (const auto& jsonUE : jsonSemestre.at("ues")) {
            auto evaluation =
                deserialiserEvaluation(jsonUE.at("evaluation"));

            UE ue{
                jsonUE.at("code").get<std::string>(),
                jsonUE.at("intitule").get<std::string>(),
                jsonUE.at("credits").get<int>(),
                jsonUE.at("coefficient").get<double>(),
                std::move(evaluation)
            };

            auto pointeur = semestre.ajouterUE(std::move(ue));

            if (!ues.emplace(pointeur->code(), pointeur).second) {
                throw FormatInvalide{
                    "Code UE dupliqué dans le fichier JSON"
                };
            }
        }

        std::vector<Etudiant> etudiants;

        for (const auto& jsonEtudiant : document.at("etudiants")) {
            Identite identite{
                jsonEtudiant.at("matricule").get<std::string>(),
                jsonEtudiant.at("nom").get<std::string>(),
                jsonEtudiant.at("prenom").get<std::string>()
            };

            Etudiant etudiant{std::move(identite)};

            for (const auto& jsonResultat :
                 jsonEtudiant.at("resultats")) {
                const auto code =
                    jsonResultat.at("code_ue").get<std::string>();

                const auto position = ues.find(code);

                if (position == ues.end()) {
                    throw FormatInvalide{
                        "Résultat associé à une UE inexistante : " + code
                    };
                }

                Note note{
                    jsonResultat.at("note").get<double>()
                };

                etudiant.enregistrerResultat(
                    position->second,
                    std::move(note)
                );
            }

            etudiants.push_back(std::move(etudiant));
        }

        std::vector<Enseignant> enseignants;

        for (const auto& jsonEnseignant : document.at("enseignants")) {
            EtatCivil etatCivil{
                jsonEnseignant.at("nom").get<std::string>(),
                jsonEnseignant.at("prenom").get<std::string>()
            };

            Enseignant enseignant{
                std::move(etatCivil),
                deserialiserGrade(
                    jsonEnseignant.at("grade").get<std::string>()
                ),
                jsonEnseignant.at("specialite").get<std::string>()
            };

            for (const auto& code :
                 jsonEnseignant.at("ues").get<std::vector<std::string>>()) {
                enseignant.attribuerUE(code);
            }

            enseignants.push_back(std::move(enseignant));
        }

        std::vector<Administratif> administratifs;

        for (const auto& jsonAdministratif :
             document.at("administratifs")) {
            EtatCivil etatCivil{
                jsonAdministratif.at("nom").get<std::string>(),
                jsonAdministratif.at("prenom").get<std::string>()
            };

            administratifs.emplace_back(
                std::move(etatCivil),
                jsonAdministratif.at("service").get<std::string>(),
                jsonAdministratif.at("fonction").get<std::string>()
            );
        }

        return DonneesUIN{
            std::move(semestre),
            std::move(etudiants),
            std::move(enseignants),
            std::move(administratifs)
        };
    } catch (const ErreurUIN&) {
        throw;
    } catch (const nlohmann::json::exception& erreur) {
        throw FormatInvalide{
            "Fichier JSON invalide : " + std::string{erreur.what()}
        };
    } catch (const std::exception& erreur) {
        throw FormatInvalide{
            "Erreur de lecture des données : " + std::string{erreur.what()}
        };
    }
}

void Persistence::exporterCSV(
    const DonneesUIN& donnees,
    const std::filesystem::path& fichier
) {
    std::ofstream sortie(fichier, std::ios::binary);

    if (!sortie) {
        throw ErreurFichier{
            "Impossible de créer le fichier CSV : " + fichier.string()
        };
    }

    sortie << "Matricule;Nom;Prenom;UE;Intitule;Note\n";

    for (const auto& etudiant : donnees.etudiants) {
        for (const auto& resultat : etudiant.resultats()) {
            if (!resultat.ue) {
                throw FormatInvalide{
                    "Résultat sans unité d'enseignement"
                };
            }

            sortie
                << protegerCSV(etudiant.matricule()) << ';'
                << protegerCSV(etudiant.nom()) << ';'
                << protegerCSV(etudiant.prenom()) << ';'
                << protegerCSV(resultat.ue->code()) << ';'
                << protegerCSV(resultat.ue->intitule()) << ';'
                << resultat.note.valeur()
                << '\n';
        }
    }

    sortie.flush();

    if (!sortie) {
        throw ErreurFichier{
            "Erreur pendant l'exportation CSV"
        };
    }
}

} // namespace uin

