#include "uincampus/bourses.hpp"

#include <nlohmann/json.hpp>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>
#include <utility>
#include <vector>

namespace uin::bourses {
namespace {

using Json = nlohmann::json;

const Etudiant* trouverEtudiant(
    std::string_view matricule,
    const std::vector<Etudiant>& etudiants) {
    const auto it = std::find_if(etudiants.begin(), etudiants.end(),
        [matricule](const Etudiant& e) { return e.matricule() == matricule; });
    return it == etudiants.end() ? nullptr : &*it;
}

bool justificatifDeclare(const Candidature& candidature, std::string_view type) {
    return std::any_of(candidature.justificatifs.begin(),
        candidature.justificatifs.end(), [type](const Justificatif& j) {
            return j.type == type && j.declare;
        });
}

std::string lireTexte(const std::string& message) {
    std::string valeur;
    while (true) {
        std::cout << message;
        if (!std::getline(std::cin, valeur))
            throw std::runtime_error("Saisie interrompue.");
        if (!valeur.empty()) return valeur;
        std::cout << "Cette valeur est obligatoire.\n";
    }
}

double lireNombre(const std::string& message) {
    std::string texte;
    while (true) {
        std::cout << message;
        if (!std::getline(std::cin, texte))
            throw std::runtime_error("Saisie interrompue.");
        try {
            std::size_t position = 0;
            const double valeur = std::stod(texte, &position);
            if (position == texte.size() && std::isfinite(valeur))
                return valeur;
        } catch (const std::exception&) {
        }
        std::cout << "Veuillez saisir un nombre valide.\n";
    }
}

int lireEntier(const std::string& message, int minimum, int maximum) {
    while (true) {
        const double valeur = lireNombre(message);
        if (valeur >= minimum && valeur <= maximum && std::floor(valeur) == valeur)
            return static_cast<int>(valeur);
        std::cout << "Veuillez saisir un entier entre " << minimum
                  << " et " << maximum << ".\n";
    }
}

std::int64_t lireMontant(const std::string& message) {
    while (true) {
        const double valeur = lireNombre(message);
        if (valeur >= 0.0 && valeur < 9223372036854775808.0
            && std::floor(valeur) == valeur)
            return static_cast<std::int64_t>(valeur);
        std::cout << "Le montant doit être un entier positif.\n";
    }
}

TypeProgramme lireTypeProgramme() {
    std::cout << "\nType de programme :\n"
              << "1. Bourse d'excellence\n"
              << "2. Bourse sociale\n"
              << "3. Aide d'urgence\n";
    return static_cast<TypeProgramme>(lireEntier("Votre choix : ", 1, 3) - 1);
}

void sauvegarderJsonAtomique(const Json& document,
                             const std::filesystem::path& fichier) {
    auto temporaire = fichier;
    temporaire += ".tmp";
    try {
        {
            std::ofstream sortie(temporaire, std::ios::out | std::ios::trunc);
            if (!sortie)
                throw std::runtime_error("Impossible d'ouvrir le fichier temporaire.");
            sortie << document.dump(4) << '\n';
            if (!sortie)
                throw std::runtime_error("Erreur pendant l'écriture du fichier JSON.");
        }
        std::filesystem::rename(temporaire, fichier);
    } catch (...) {
        std::error_code erreur;
        std::filesystem::remove(temporaire, erreur);
        throw;
    }
}

Json serialiserEtudiant(const Etudiant& etudiant) {
    Json resultats = Json::array();
    for (const ResultatUE& resultat : etudiant.resultats()) {
        resultats.push_back({
            {"code", resultat.ue->code()},
            {"intitule", resultat.ue->intitule()},
            {"credits", resultat.ue->credits()},
            {"coefficient", resultat.ue->coefficient()},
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

void sauvegarderEtudiants(const std::vector<Etudiant>& etudiants,
                          const std::filesystem::path& fichier) {
    Json liste = Json::array();
    for (const Etudiant& etudiant : etudiants)
        liste.push_back(serialiserEtudiant(etudiant));
    sauvegarderJsonAtomique(Json{{"version", 1}, {"etudiants", std::move(liste)}},
                            fichier);
}

void chargerEtudiants(std::vector<Etudiant>& etudiants,
                      const std::filesystem::path& fichier) {
    if (!std::filesystem::exists(fichier)) return;

    std::ifstream entree(fichier);
    if (!entree)
        throw std::runtime_error("Impossible d'ouvrir le fichier des étudiants.");

    Json document;
    entree >> document;
    if (document.at("version").get<int>() != 1)
        throw std::runtime_error("Version du fichier des étudiants non prise en charge.");

    for (const Json& element : document.at("etudiants")) {
        const std::string matricule = element.at("matricule").get<std::string>();
        if (trouverEtudiant(matricule, etudiants) != nullptr)
            continue;

        Etudiant etudiant(Identite{
            matricule,
            element.at("nom").get<std::string>(),
            element.at("prenom").get<std::string>()
        });

        for (const Json& r : element.at("resultats")) {
            const double valeurNote = r.at("note").get<double>();
            auto note = Note::essayer(valeurNote);
            if (!note)
                throw std::runtime_error("Une note enregistrée est invalide.");

            auto ue = std::make_shared<UE>(
                r.at("code").get<std::string>(),
                r.at("intitule").get<std::string>(),
                r.at("credits").get<int>(),
                r.at("coefficient").get<double>()
            );
            etudiant.enregistrerResultat(std::move(ue), *note);
        }
        etudiants.push_back(std::move(etudiant));
    }
}

void creerEtudiant(std::vector<Etudiant>& etudiants,
                   const std::filesystem::path& fichierEtudiants) {
    std::cout << "\n--- CRÉATION D'UN ÉTUDIANT ---\n";
    Identite identite;
    identite.matricule = lireTexte("Matricule : ");
    if (trouverEtudiant(identite.matricule, etudiants))
        throw std::invalid_argument("Ce matricule existe déjà.");

    identite.nom = lireTexte("Nom : ");
    identite.prenom = lireTexte("Prénom : ");

    Etudiant etudiant(std::move(identite));
    const int nombre = lireEntier("Nombre d'UE/résultats à enregistrer : ", 0, 30);

    for (int i = 0; i < nombre; ++i) {
        std::cout << "\n--- UE " << i + 1 << " ---\n";
        const std::string code = lireTexte("Code de l'UE : ");
        const std::string intitule = lireTexte("Intitulé : ");
        const int credits = lireEntier("Nombre de crédits : ", 1, 60);
        double coefficient = lireNombre("Coefficient : ");
        while (coefficient <= 0.0) {
            std::cout << "Le coefficient doit être supérieur à zéro.\n";
            coefficient = lireNombre("Coefficient : ");
        }

        const double valeur = lireNombre("Note sur 20 : ");
        auto note = Note::essayer(valeur);
        while (!note) {
            std::cout << "La note doit être comprise entre 0 et 20.\n";
            note = Note::essayer(lireNombre("Note sur 20 : "));
        }

        auto ue = std::make_shared<UE>(code, intitule, credits, coefficient);
        etudiant.enregistrerResultat(std::move(ue), *note);
    }

    etudiants.push_back(std::move(etudiant));
    try {
        sauvegarderEtudiants(etudiants, fichierEtudiants);
    } catch (...) {
        etudiants.pop_back();
        throw;
    }
    std::cout << "\nÉtudiant enregistré avec succès.\n";
}

void afficherEtudiants(const std::vector<Etudiant>& etudiants) {
    std::cout << "\n--- ÉTUDIANTS DISPONIBLES ---\n";
    if (etudiants.empty()) {
        std::cout << "Aucun étudiant enregistré.\n";
        return;
    }
    for (const Etudiant& e : etudiants) {
        std::cout << "\nMatricule : " << e.matricule()
                  << "\nNom : " << e.nom()
                  << "\nPrénom : " << e.prenom()
                  << "\nCrédits obtenus : " << e.creditsObtenus()
                  << "\n";
        if (e.aDesResultats())
            std::cout << "Moyenne : " << e.moyenne() << "/20\n";
        else
            std::cout << "Aucun résultat académique.\n";
    }
}

void afficherProgrammes(const GestionBourses& gestion) {
    std::cout << "\n--- PROGRAMMES D'AIDE ---\n";
    if (gestion.programmes().empty()) {
        std::cout << "Aucun programme enregistré.\n";
        return;
    }
    for (const Programme& p : gestion.programmes()) {
        std::cout << "\nIdentifiant : " << p.identifiant
                  << "\nNom : " << p.nom
                  << "\nType : " << static_cast<int>(p.type) + 1
                  << "\nMontant : " << p.montant
                  << "\nNombre de critères : " << p.criteres.size()
                  << "\nStatut : " << (p.actif ? "Actif" : "Inactif") << '\n';
    }
}

void creerProgramme(GestionBourses& gestion) {
    Programme programme;
    std::cout << "\n--- CRÉATION D'UN PROGRAMME ---\n";
    programme.identifiant = lireTexte("Identifiant : ");
    programme.nom = lireTexte("Nom du programme : ");
    programme.type = lireTypeProgramme();
    programme.montant = lireMontant("Montant de la bourse : ");
    const int nombre = lireEntier("Nombre de critères : ", 0, 50);

    for (int i = 0; i < nombre; ++i) {
        Critere critere;
        std::cout << "\nCritère " << i + 1 << " :\n"
                  << "1. Moyenne minimale\n"
                  << "2. Crédits minimaux\n"
                  << "3. Revenu familial maximal\n"
                  << "4. Justificatif obligatoire\n"
                  << "5. Inscription administrative\n";
        critere.type = static_cast<TypeCritere>(
            lireEntier("Type : ", 1, 5) - 1);
        critere.description = lireTexte("Description : ");

        if (critere.type == TypeCritere::MoyenneMinimale
            || critere.type == TypeCritere::CreditsMinimaux
            || critere.type == TypeCritere::RevenuFamilialMaximal)
            critere.seuil = lireNombre("Seuil : ");

        if (critere.type == TypeCritere::JustificatifObligatoire)
            critere.justificatifRequis = lireTexte("Type de justificatif requis : ");

        programme.criteres.push_back(std::move(critere));
    }
    gestion.ajouterProgramme(std::move(programme));
    std::cout << "\nProgramme enregistré avec succès.\n";
}

void deposerCandidature(GestionBourses& gestion,
                        const std::vector<Etudiant>& etudiants) {
    if (gestion.programmes().empty()) {
        std::cout << "Créez d'abord un programme de bourse.\n";
        return;
    }
    Candidature candidature;
    std::cout << "\n--- DÉPÔT D'UNE CANDIDATURE ---\n";
    candidature.identifiant = lireTexte("Identifiant de candidature : ");
    candidature.matriculeEtudiant = lireTexte("Matricule étudiant : ");
    afficherProgrammes(gestion);
    candidature.identifiantProgramme = lireTexte("Identifiant du programme choisi : ");

    const double revenu = lireNombre("Revenu familial mensuel : ");
    if (revenu < 0.0)
        throw std::invalid_argument("Le revenu familial ne peut pas être négatif.");
    candidature.situationSociale.revenuFamilialMensuel = revenu;

    const int nombre = lireEntier("Nombre de justificatifs déclarés : ", 0, 50);
    for (int i = 0; i < nombre; ++i) {
        Justificatif j;
        j.type = lireTexte("Type de justificatif : ");
        j.reference = lireTexte("Référence du document : ");
        j.declare = true;
        candidature.justificatifs.push_back(std::move(j));
    }
    gestion.ajouterCandidature(std::move(candidature), etudiants);
    std::cout << "\nCandidature enregistrée avec succès.\n";
}

void afficherCandidatures(const GestionBourses& gestion) {
    std::cout << "\n--- CANDIDATURES ENREGISTRÉES ---\n";
    if (gestion.candidatures().empty()) {
        std::cout << "Aucune candidature enregistrée.\n";
        return;
    }
    for (const Candidature& c : gestion.candidatures()) {
        std::cout << "\nIdentifiant : " << c.identifiant
                  << "\nMatricule : " << c.matriculeEtudiant
                  << "\nProgramme : " << c.identifiantProgramme
                  << "\nJustificatifs déclarés : " << c.justificatifs.size()
                  << '\n';
    }
}

void evaluerCandidature(const GestionBourses& gestion,
                        const std::vector<Etudiant>& etudiants) {
    if (gestion.candidatures().empty()) {
        std::cout << "Aucune candidature à évaluer.\n";
        return;
    }
    const auto identifiant = lireTexte("Identifiant de la candidature : ");
    const auto resultat = gestion.evaluer(identifiant, etudiants);
    std::cout << "\n--- RÉSULTAT DE L'ÉVALUATION ---\n"
              << "Candidature : " << resultat.identifiantCandidature
              << "\nÉtudiant : " << resultat.matriculeEtudiant
              << "\nÉligibilité : "
              << (resultat.eligible ? "ÉLIGIBLE" : "NON ÉLIGIBLE") << '\n';
    for (const ResultatCritere& c : resultat.criteres) {
        std::cout << "\nCritère : " << c.description
                  << "\nRésultat : " << (c.satisfait ? "Satisfait" : "Non satisfait")
                  << "\nExplication : " << c.explication << '\n';
    }
}

Json serialiserProgramme(const Programme& p) {
    Json criteres = Json::array();
    for (const Critere& c : p.criteres) {
        criteres.push_back({
            {"type", static_cast<int>(c.type)}, {"seuil", c.seuil},
            {"description", c.description},
            {"justificatif_requis", c.justificatifRequis}
        });
    }
    return {{"identifiant", p.identifiant}, {"nom", p.nom},
            {"type", static_cast<int>(p.type)}, {"montant", p.montant},
            {"criteres", std::move(criteres)}, {"actif", p.actif}};
}

Programme deserialiserProgramme(const Json& j) {
    Programme p;
    p.identifiant = j.at("identifiant").get<std::string>();
    p.nom = j.at("nom").get<std::string>();
    const int type = j.at("type").get<int>();
    if (type < 0 || type > 2)
        throw std::runtime_error("Type de programme JSON invalide.");
    p.type = static_cast<TypeProgramme>(type);
    p.montant = j.at("montant").get<std::int64_t>();
    p.actif = j.at("actif").get<bool>();
    for (const Json& element : j.at("criteres")) {
        Critere c;
        const int t = element.at("type").get<int>();
        if (t < 0 || t > 4)
            throw std::runtime_error("Type de critère JSON invalide.");
        c.type = static_cast<TypeCritere>(t);
        c.seuil = element.at("seuil").get<double>();
        c.description = element.at("description").get<std::string>();
        c.justificatifRequis = element.at("justificatif_requis").get<std::string>();
        p.criteres.push_back(std::move(c));
    }
    return p;
}

Json serialiserCandidature(const Candidature& c) {
    Json justificatifs = Json::array();
    for (const Justificatif& j : c.justificatifs) {
        justificatifs.push_back({
            {"type", j.type}, {"reference", j.reference}, {"declare", j.declare}
        });
    }
    return {
        {"identifiant", c.identifiant}, {"matricule", c.matriculeEtudiant},
        {"programme", c.identifiantProgramme},
        {"revenu_familial_mensuel",
            c.situationSociale.revenuFamilialMensuel
                ? Json(*c.situationSociale.revenuFamilialMensuel) : Json(nullptr)},
        {"justificatifs", std::move(justificatifs)}
    };
}

Candidature deserialiserCandidature(const Json& j) {
    Candidature c;
    c.identifiant = j.at("identifiant").get<std::string>();
    c.matriculeEtudiant = j.at("matricule").get<std::string>();
    c.identifiantProgramme = j.at("programme").get<std::string>();
    const Json& revenu = j.at("revenu_familial_mensuel");
    if (!revenu.is_null())
        c.situationSociale.revenuFamilialMensuel = revenu.get<double>();
    for (const Json& element : j.at("justificatifs")) {
        Justificatif x;
        x.type = element.at("type").get<std::string>();
        x.reference = element.at("reference").get<std::string>();
        x.declare = element.at("declare").get<bool>();
        c.justificatifs.push_back(std::move(x));
    }
    return c;
}

} // namespace

void GestionBourses::ajouterProgramme(Programme p) {
    if (p.identifiant.empty())
        throw std::invalid_argument("L'identifiant du programme est obligatoire.");
    if (p.nom.empty())
        throw std::invalid_argument("Le nom du programme est obligatoire.");
    if (p.montant < 0)
        throw std::invalid_argument("Le montant du programme ne peut pas être négatif.");
    if (trouverProgramme(p.identifiant))
        throw std::invalid_argument("Un programme portant cet identifiant existe déjà.");
    programmes_.push_back(std::move(p));
}

void GestionBourses::ajouterCandidature(
    Candidature c, const std::vector<Etudiant>& etudiants) {
    if (c.identifiant.empty())
        throw std::invalid_argument("L'identifiant de la candidature est obligatoire.");
    if (trouverCandidature(c.identifiant))
        throw std::invalid_argument("Cette candidature existe déjà.");
    if (!trouverEtudiant(c.matriculeEtudiant, etudiants))
        throw std::invalid_argument("Aucun étudiant ne correspond à ce matricule.");
    const Programme* p = trouverProgramme(c.identifiantProgramme);
    if (!p) throw std::invalid_argument("Le programme demandé n'existe pas.");
    if (!p->actif) throw std::invalid_argument("Ce programme est inactif.");
    candidatures_.push_back(std::move(c));
}

void GestionBourses::sauvegarder(const std::filesystem::path& fichier) const {
    Json programmes = Json::array();
    Json candidatures = Json::array();
    for (const Programme& p : programmes_) programmes.push_back(serialiserProgramme(p));
    for (const Candidature& c : candidatures_)
        candidatures.push_back(serialiserCandidature(c));
    sauvegarderJsonAtomique(
        Json{{"version", 1}, {"programmes", std::move(programmes)},
             {"candidatures", std::move(candidatures)}}, fichier);
}

void GestionBourses::charger(const std::filesystem::path& fichier,
                             const std::vector<Etudiant>& etudiants) {
    if (!std::filesystem::exists(fichier)) return;
    std::ifstream entree(fichier);
    if (!entree) throw std::runtime_error("Impossible d'ouvrir le fichier des bourses.");
    Json document;
    entree >> document;
    if (document.at("version").get<int>() != 1)
        throw std::runtime_error("Version du fichier des bourses non prise en charge.");

    std::vector<Programme> nouveauxProgrammes;
    std::vector<Candidature> nouvellesCandidatures;
    for (const Json& element : document.at("programmes"))
        nouveauxProgrammes.push_back(deserialiserProgramme(element));

    for (const Json& element : document.at("candidatures")) {
        Candidature c = deserialiserCandidature(element);
        if (!trouverEtudiant(c.matriculeEtudiant, etudiants))
            throw std::runtime_error(
                "Un étudiant enregistré dans les candidatures est absent du socle.");
        const auto p = std::find_if(nouveauxProgrammes.begin(), nouveauxProgrammes.end(),
            [&c](const Programme& x) { return x.identifiant == c.identifiantProgramme; });
        if (p == nouveauxProgrammes.end())
            throw std::runtime_error("Une candidature référence un programme inexistant.");
        nouvellesCandidatures.push_back(std::move(c));
    }
    programmes_ = std::move(nouveauxProgrammes);
    candidatures_ = std::move(nouvellesCandidatures);
}

EvaluationEligibilite GestionBourses::evaluer(
    std::string_view identifiant, const std::vector<Etudiant>& etudiants) const {
    const Candidature* c = trouverCandidature(identifiant);
    if (!c) throw std::invalid_argument("Candidature introuvable.");
    const Programme* p = trouverProgramme(c->identifiantProgramme);
    if (!p) throw std::runtime_error("Programme associé à la candidature introuvable.");
    const Etudiant* e = trouverEtudiant(c->matriculeEtudiant, etudiants);
    if (!e) throw std::runtime_error("Étudiant associé à la candidature introuvable.");

    EvaluationEligibilite resultat;
    resultat.identifiantCandidature = c->identifiant;
    resultat.matriculeEtudiant = c->matriculeEtudiant;
    resultat.eligible = true;

    for (const Critere& critere : p->criteres) {
        ResultatCritere r;
        r.description = critere.description;
        switch (critere.type) {
        case TypeCritere::MoyenneMinimale:
            r.satisfait = e->aDesResultats() && e->moyenne() >= critere.seuil;
            r.explication = !e->aDesResultats()
                ? "Aucun résultat académique disponible."
                : r.satisfait ? "La moyenne minimale est atteinte."
                              : "La moyenne est inférieure au seuil exigé.";
            break;
        case TypeCritere::CreditsMinimaux:
            r.satisfait = e->creditsObtenus() >= critere.seuil;
            r.explication = r.satisfait ? "Le nombre minimal de crédits est atteint."
                                        : "Le nombre de crédits est insuffisant.";
            break;
        case TypeCritere::RevenuFamilialMaximal:
            if (!c->situationSociale.revenuFamilialMensuel) {
                r.satisfait = false;
                r.explication = "Le revenu familial n'a pas été renseigné.";
            } else {
                const double revenu = *c->situationSociale.revenuFamilialMensuel;
                r.satisfait = std::isfinite(revenu) && revenu >= 0.0
                              && revenu <= critere.seuil;
                r.explication = r.satisfait
                    ? "Le revenu familial respecte le plafond."
                    : "Le revenu familial dépasse le plafond ou est invalide.";
            }
            break;
        case TypeCritere::JustificatifObligatoire:
            r.satisfait = !critere.justificatifRequis.empty()
                && justificatifDeclare(*c, critere.justificatifRequis);
            r.explication = r.satisfait
                ? "Le justificatif obligatoire est déclaré."
                : "Justificatif obligatoire absent : " + critere.justificatifRequis;
            break;
        case TypeCritere::InscriptionAdministrative:
            r.satisfait = justificatifDeclare(*c, "Inscription administrative");
            r.explication = r.satisfait
                ? "Le justificatif d'inscription administrative est déclaré."
                : "Justificatif d'inscription administrative absent.";
            break;
        }
        if (!r.satisfait) resultat.eligible = false;
        resultat.criteres.push_back(std::move(r));
    }
    return resultat;
}

const std::vector<Programme>& GestionBourses::programmes() const noexcept {
    return programmes_;
}

const std::vector<Candidature>& GestionBourses::candidatures() const noexcept {
    return candidatures_;
}

const Programme* GestionBourses::trouverProgramme(std::string_view id) const noexcept {
    const auto it = std::find_if(programmes_.begin(), programmes_.end(),
        [id](const Programme& p) { return p.identifiant == id; });
    return it == programmes_.end() ? nullptr : &*it;
}

const Candidature* GestionBourses::trouverCandidature(std::string_view id) const noexcept {
    const auto it = std::find_if(candidatures_.begin(), candidatures_.end(),
        [id](const Candidature& c) { return c.identifiant == id; });
    return it == candidatures_.end() ? nullptr : &*it;
}

void executerMenu(std::vector<Etudiant>& etudiants) {
    const std::filesystem::path fichierBourses{"bourses.json"};
    const std::filesystem::path fichierEtudiants{"etudiants-bourses.json"};

    try {
        chargerEtudiants(etudiants, fichierEtudiants);
    } catch (const std::exception& erreur) {
        std::cerr << "Erreur de chargement des étudiants : "
                  << erreur.what() << '\n';
        return;
    }

    GestionBourses gestion;
    try {
        gestion.charger(fichierBourses, etudiants);
    } catch (const std::exception& erreur) {
        std::cerr << "Erreur de chargement des bourses : "
                  << erreur.what() << '\n';
        return;
    }

    bool continuer = true;
    while (continuer) {
        std::cout
            << "\n====================================\n"
            << "       GESTION DES BOURSES\n"
            << "====================================\n"
            << "1. Créer un étudiant\n"
            << "2. Afficher les étudiants\n"
            << "3. Créer un programme d'aide\n"
            << "4. Afficher les programmes\n"
            << "5. Déposer une candidature\n"
            << "6. Afficher les candidatures\n"
            << "7. Évaluer une candidature\n"
            << "8. Retour\n"
            << "====================================\n";

        const int choix = lireEntier("Votre choix : ", 1, 8);
        try {
            switch (choix) {
            case 1:
                creerEtudiant(etudiants, fichierEtudiants);
                break;
            case 2:
                afficherEtudiants(etudiants);
                break;
            case 3:
                creerProgramme(gestion);
                gestion.sauvegarder(fichierBourses);
                break;
            case 4:
                afficherProgrammes(gestion);
                break;
            case 5:
                deposerCandidature(gestion, etudiants);
                gestion.sauvegarder(fichierBourses);
                break;
            case 6:
                afficherCandidatures(gestion);
                break;
            case 7:
                evaluerCandidature(gestion, etudiants);
                break;
            case 8:
                continuer = false;
                break;
            }
        } catch (const std::exception& erreur) {
            std::cerr << "\nErreur : " << erreur.what() << '\n';
        }
    }
}

} // namespace uin::bourses
