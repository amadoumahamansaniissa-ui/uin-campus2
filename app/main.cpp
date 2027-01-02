#include "uincampus/uincampus.hpp"
#include "uincampus/persistence.hpp"
#include "uincampus/bourses.hpp"

#include <cstddef>
#include <cstdlib>
#include <exception>
#include <filesystem>
#include <iostream>
#include <memory>
#include <print>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace {

enum class Suite {
  Continuer,
  Terminer,
  Erreur,
  Carnet,
  Examens,
  Matrice,
  Personnes,
  Bourses
};

struct Options {
  Suite suite{Suite::Continuer};
  std::filesystem::path fichierDonnees;
  std::filesystem::path fichierSauvegarde;
  std::filesystem::path fichierCSV;
};

void afficherAide() {
  std::println("UIN-Campus - Système de gestion académique");
  std::println("Utilisation : uin-campus [option]");
  std::println("");
  std::println("Options disponibles :");
  std::println("  --version             Afficher la version");
  std::println("  --aide                Afficher cette aide");
  std::println("  --carnet              Ouvrir le carnet de notes TP4");
  std::println("  --examens             Afficher le planning des examens TP10");
  std::println("  --matrice             Calculer les moyennes pondérées TP11");
  std::println("  --personnes           Démonstration POO TP12/TP13");
  std::println("  --bourses             Gestion des bourses et aides sociales");
  std::println("  --sauvegarder fichier Enregistrer les données en JSON");
  std::println("  --donnees fichier     Charger les données JSON");
  std::println("  --export-csv fichier  Exporter les résultats en CSV");
  std::println("");
  std::println("Exemple :");
  std::println("  uin-campus --donnees semestre.json --export-csv resultats.csv");
}

Options traiterOptions(std::span<char *> arguments) {
  Options options;

  for (std::size_t i = 1; i < arguments.size(); ++i) {
    const std::string_view option{arguments[i]};

    if (option == "--version") {
      std::println("UIN-Campus");
      std::println("Version : {}", uin::version());
      std::println("Compilation : {}", uin::typeCompilation());
      std::println("Compilateur : {}", uin::compilateur());
      options.suite = Suite::Terminer;
      return options;
    }

    if (option == "--aide") {
      afficherAide();
      options.suite = Suite::Terminer;
      return options;
    }

    if (option == "--carnet") {
      options.suite = Suite::Carnet;
      continue;
    }

    if (option == "--examens") {
      options.suite = Suite::Examens;
      continue;
    }

    if (option == "--matrice") {
      options.suite = Suite::Matrice;
      continue;
    }

    if (option == "--personnes") {
      options.suite = Suite::Personnes;
      continue;
    }

    if (option == "--bourses") {
      options.suite = Suite::Bourses;
      continue;
    }

    if (option == "--donnees" ||
        option == "--sauvegarder" ||
        option == "--export-csv") {

      if (i + 1 >= arguments.size()) {
        std::cerr << "Erreur : fichier manquant après "
                  << option << ".\n";
        options.suite = Suite::Erreur;
        return options;
      }

      const std::filesystem::path fichier{arguments[++i]};

      if (fichier.empty()) {
        std::cerr << "Erreur : nom de fichier vide.\n";
        options.suite = Suite::Erreur;
        return options;
      }

      if (option == "--donnees") {
        options.fichierDonnees = fichier;
      } else if (option == "--sauvegarder") {
        options.fichierSauvegarde = fichier;
      } else {
        options.fichierCSV = fichier;
      }

      continue;
    }

    std::cerr << "Option inconnue : " << option << '\n';
    std::cerr << "Utilisez --aide pour afficher les options.\n";

    options.suite = Suite::Erreur;
    return options;
  }

  if (!options.fichierDonnees.empty() &&
      !options.fichierSauvegarde.empty()) {
    std::cerr << "Erreur : choisissez le chargement ou la sauvegarde.\n";
    options.suite = Suite::Erreur;
  }

  return options;
}

void afficherDonnees(const uin::DonneesUIN &donnees) {
  std::println("\n===== DONNÉES UIN- CAMPUS CHARGÉES =====");

  std::println("Semestre : {}", donnees.semestre.libelle());

  std::println("\n===== UNITÉS D'ENSEIGNEMENT =====");

  for (const auto &ue : donnees.semestre.ues()) {
    std::println("{} - {}", ue->code(), ue->intitule());
    std::println("Crédits : {}", ue->credits());
    std::println("Coefficient : {:.2f}", ue->coefficient());
    std::println("Évaluation : {}", ue->evaluation().description());
  }

  std::println("\nNombre d'UE : {}", donnees.semestre.ues().size());
  std::println("Total des crédits : {}",
               donnees.semestre.totalCredits());

  std::println("\n===== ÉTUDIANTS =====");

  for (const auto &etudiant : donnees.etudiants) {
    std::println("\nMatricule : {}", etudiant.matricule());
    std::println("Nom : {}", etudiant.nomComplet());

    for (const auto &resultat : etudiant.resultats()) {
      std::println(
          "{} - {} : {:.2f}/20",
          resultat.ue->code(),
          resultat.ue->intitule(),
          resultat.note.valeur());
    }

    if (etudiant.aDesResultats()) {
      std::println("Moyenne : {:.2f}/20",
                   uin::arrondir(etudiant.moyenne()));
      std::println("Crédits obtenus : {}",
                   etudiant.creditsObtenus());
      std::println("Mention : {}",
                   uin::libelle(etudiant.mention()));
    }
  }

  std::println("\nNombre d'étudiants : {}",
               donnees.etudiants.size());

  std::println("\nNombre d'enseignants : {}",
               donnees.enseignants.size());

  std::println("Nombre d'administratifs : {}",
               donnees.administratifs.size());

  std::println("\n===== FIN DU CHARGEMENT =====");
}

void executerPlanningExamens() {
  using uin::Examen;

  std::println("===== PLANNING DES EXAMENS =====");

  const auto e1 = Examen::planifier("UE101", "Salle A", {1, 8 * 60, 120});
  const auto e2 = Examen::planifier("UE102", "Salle A", {1, 9 * 60, 90});
  const auto e3 = Examen::planifier("UE103", "Salle B", {1, 9 * 60, 120});

  std::println("{} - Salle {} : jour {}, début {} min, durée {} min",
               e1.codeUE(), e1.salle(), e1.creneau().jour,
               e1.creneau().debutMinutes, e1.creneau().dureeMinutes);

  std::println("{} - Salle {} : jour {}, début {} min, durée {} min",
               e2.codeUE(), e2.salle(), e2.creneau().jour,
               e2.creneau().debutMinutes, e2.creneau().dureeMinutes);

  std::println("{} - Salle {} : jour {}, début {} min, durée {} min",
               e3.codeUE(), e3.salle(), e3.creneau().jour,
               e3.creneau().debutMinutes, e3.creneau().dureeMinutes);

  std::println("Nombre d'examens planifiés : {}", Examen::nombrePlanifies());

  std::println("Chevauchement e1/e2 : {}",
               seChevauchent(e1, e2) ? "Oui" : "Non");

  std::println("Chevauchement e1/e3 : {}",
               seChevauchent(e1, e3) ? "Oui" : "Non");
}

void executerMatrices() {
  std::println("===== TP11 : CALCUL DES MOYENNES PONDÉRÉES =====");

  const uin::Matrice notes{{12.0, 15.0, 9.0},
                           {14.0, 11.0, 16.0},
                           {8.0, 10.0, 12.0},
                           {17.0, 13.5, 15.0}};

  const uin::Matrice coefficients{{4.0}, {3.0}, {2.0}};

  std::println("\nMatrice des notes :");
  std::cout << notes;

  std::println("\nMatrice des coefficients :");
  std::cout << coefficients;

  const double sommeCoefficients = 4.0 + 3.0 + 2.0;

  const uin::Matrice sommesPonderees = notes * coefficients;
  const uin::Matrice moyennes = sommesPonderees * (1.0 / sommeCoefficients);

  std::println("\nSommes pondérées :");
  std::cout << sommesPonderees;

  std::println("\nMoyennes des quatre étudiants :");
  std::cout << moyennes;

  std::println("\nSomme des coefficients : {:.0f}", sommeCoefficients);
}

std::unique_ptr<uin::ModeEvaluation> saisirModeEvaluation() {
  std::println("\n===== CHOIX DU MODE D'ÉVALUATION =====");
  std::println("1. Examen final uniquement");
  std::println("2. Contrôle continu + examen");
  std::println("3. Moyenne de plusieurs devoirs");

  const int choix = uin::lireEntier("Votre choix : ", 1, 3);

  switch (choix) {
  case 1:
    return std::make_unique<uin::ExamenSeul>();

  case 2: {
    const int poids = uin::lireEntier(
        "Poids du contrôle continu (10 à 90 %) : ", 10, 90);

    return std::make_unique<uin::ControleContinuEtExamen>(
        static_cast<double>(poids) / 100.0);
  }

  case 3: {
    const int nombre = uin::lireEntier(
        "Nombre de devoirs (2 à 10) : ", 2, 10);

    return std::make_unique<uin::MoyenneDesDevoirs>(nombre);
  }

  default:
    throw std::logic_error("Mode d'évaluation inconnu");
  }
}

uin::Note saisirNoteFinale(const uin::UE &ue) {
  const uin::ModeEvaluation &evaluation = ue.evaluation();

  std::println("\nÉvaluation de l'UE : {}", ue.code());
  std::println("Mode : {}", evaluation.description());

  std::vector<uin::Note> epreuves;
  epreuves.reserve(evaluation.nombreEpreuves());

  for (std::size_t i = 0; i < evaluation.nombreEpreuves(); ++i) {
    const std::string libelle = evaluation.libelleEpreuve(i);

    epreuves.emplace_back(
        uin::lireNote(std::string{libelle} + " sur 20 : "));
  }

  return ue.noteFinale(std::span<const uin::Note>{epreuves});
}

void afficherSignataire(std::string_view role,
                        const uin::Personne &personne) {
  std::println("{} : {} ({})",
               role, personne.nomComplet(), personne.statut());
}

void afficherAnnuaire(
    std::span<const uin::Personne *const> personnes) {
  std::println("\n===== ANNUAIRE POLYMORPHE =====");

  for (const uin::Personne *personne : personnes) {
    if (personne != nullptr) {
      std::println("{} : {}",
                   personne->statut(),
                   personne->nomComplet());
    }
  }
}

void executerDemonstrationPersonnes() {
  std::println("===== TP13 : POLYMORPHISME DES PERSONNES =====");

  uin::Enseignant responsable{
      uin::EtatCivil{.nom = "Issa", .prenom = "Amadou"},
      uin::Grade::Professeur,
      "Informatique"};

  responsable.attribuerUE("UE101");
  responsable.attribuerUE("UE102");

  uin::Administratif agent{
      uin::EtatCivil{.nom = "Mahamane", .prenom = "Amina"},
      "Scolarité",
      "Agent de scolarité"};

  std::vector<std::unique_ptr<uin::Personne>> personnes;

  personnes.push_back(std::make_unique<uin::Enseignant>(responsable));
  personnes.push_back(std::make_unique<uin::Administratif>(agent));

  std::vector<const uin::Personne *> annuaire;

  for (const auto &personne : personnes) {
    annuaire.push_back(personne.get());
  }

  afficherSignataire("Responsable pédagogique", responsable);
  afficherSignataire("Agent administratif", agent);

  afficherAnnuaire(
      std::span<const uin::Personne *const>{annuaire});
}

uin::DonneesUIN executerGestionNotes() {
  std::println("===== TP14.20 : UE PARTAGÉES ET SEMESTRE =====");

  const std::string libelle =
      uin::lireTexteNonVide("Libellé du semestre : ");

  uin::Semestre semestre{libelle};

  const int nombreUE = uin::lireEntier("Nombre d'UE : ", 1, 20);

  for (int i = 0; i < nombreUE; ++i) {
    std::println("\n========== UE {} ==========", i + 1);

    const std::string code =
        uin::lireTexteNonVide("Code de l'UE : ");

    if (semestre.chercher(code)) {
      std::println("L'UE {} existe déjà. Elle est ignorée.", code);
      continue;
    }

    const std::string intitule =
        uin::lireTexteNonVide("Intitulé de l'UE : ");

    const int credits =
        uin::lireEntier("Nombre de crédits : ", 1, 60);

    const int coefficient =
        uin::lireEntier("Coefficient (0 = crédits) : ", 0, 10);

    auto evaluationUnique = saisirModeEvaluation();

    std::shared_ptr<const uin::ModeEvaluation> evaluation{
        std::move(evaluationUnique)};

    const double coefficientFinal =
        coefficient == 0
            ? static_cast<double>(credits)
            : static_cast<double>(coefficient);

    uin::UE ue{
        code,
        intitule,
        credits,
        coefficientFinal,
        std::move(evaluation)};

    try {
      const auto uePartagee = semestre.ajouterUE(std::move(ue));
      std::println("UE {} ajoutée au semestre.", uePartagee->code());

    } catch (const uin::ConflitDonnees &erreur) {
      std::println("Conflit : {}. Cette UE est ignorée.", erreur.what());
    }
  }

  if (semestre.ues().empty()) {
    throw std::runtime_error("Le semestre ne contient aucune UE.");
  }

  std::println("\n===== PROGRAMME DU SEMESTRE =====");
  std::println("Semestre : {}", semestre.libelle());

  for (const auto &ue : semestre.ues()) {
    std::println("{} - {} | {} crédits | coefficient {:.1f}",
                 ue->code(),
                 ue->intitule(),
                 ue->credits(),
                 ue->coefficient());

    std::println("Mode d'évaluation : {}",
                 ue->evaluation().description());
  }

  std::println("Nombre d'UE : {}", semestre.ues().size());
  std::println("Total des crédits : {}", semestre.totalCredits());

  const int nombreEtudiants =
      uin::lireEntier("\nNombre d'étudiants : ", 1, 20);

  std::vector<std::unique_ptr<uin::Etudiant>> etudiants;
  etudiants.reserve(static_cast<std::size_t>(nombreEtudiants));

  for (int i = 0; i < nombreEtudiants; ++i) {
    std::println("\n========== ÉTUDIANT {} ==========", i + 1);

    const std::string matricule =
        uin::lireTexteNonVide("Matricule : ");

    const std::string nom =
        uin::lireTexteNonVide("Nom : ");

    const std::string prenom =
        uin::lireTexteNonVide("Prénom : ");

    auto etudiant = std::make_unique<uin::Etudiant>(
        uin::Identite{
            .matricule = matricule,
            .nom = nom,
            .prenom = prenom
        });

    for (const auto &ue : semestre.ues()) {
      std::println("\n--- {} : {} ---", ue->code(), ue->intitule());

      const uin::Note note = saisirNoteFinale(*ue);

      etudiant->enregistrerResultat(ue, note);
    }

    etudiants.push_back(std::move(etudiant));
  }

  uin::Enseignant responsable{
      uin::EtatCivil{.nom = "Issa", .prenom = "Amadou"},
      uin::Grade::Professeur,
      "Informatique"};

  uin::Administratif agent{
      uin::EtatCivil{.nom = "Mahamane", .prenom = "Amina"},
      "Scolarité",
      "Agent de scolarité"};

  for (const auto &etudiant : etudiants) {
    std::println("\n========== RÉSULTATS ==========");
    std::println("Matricule : {}", etudiant->matricule());
    std::println("Étudiant : {}", etudiant->nomComplet());

    for (const uin::ResultatUE &resultat : etudiant->resultats()) {
      std::println("\nUE : {} - {}",
                   resultat.ue->code(),
                   resultat.ue->intitule());

      std::println("Coefficient : {}", resultat.ue->coefficient());
      std::println("Crédits : {}", resultat.ue->credits());
      std::println("Note finale : {:.2f}/20", resultat.note.valeur());

      std::println("Résultat : {}",
                   resultat.note.estValidante()
                       ? "Validée"
                       : "Non validée");
    }

    std::println("\nMoyenne générale : {:.2f}/20",
                 uin::arrondir(etudiant->moyenne()));

    std::println("Crédits obtenus : {}", etudiant->creditsObtenus());
    std::println("Crédits inscrits : {}", etudiant->creditsInscrits());
    std::println("Mention : {}", uin::libelle(etudiant->mention()));

    std::println("\n========== SIGNATAIRES ==========");
    afficherSignataire("Responsable pédagogique", responsable);
    afficherSignataire("Agent administratif", agent);

    std::vector<const uin::Personne *> annuaire{
        &responsable,
        &agent,
        etudiant.get()
    };

    afficherAnnuaire(
        std::span<const uin::Personne *const>{annuaire});
  }

  std::println("\n===== VÉRIFICATION DU PARTAGE DES UE =====");

  for (const auto &ue : semestre.ues()) {
    std::println(
        "{} : {} propriétaire(s) partagé(s)",
        ue->code(),
        ue.use_count());

    std::println(
        "Attendu : {} propriétaire(s) "
        "(1 semestre + {} étudiant(s))",
        nombreEtudiants + 1,
        nombreEtudiants);
  }

  std::println("\n===== FIN DU SEMESTRE =====");

  std::vector<uin::Etudiant> etudiantsSauvegardes;
  etudiantsSauvegardes.reserve(etudiants.size());

  for (auto &etudiant : etudiants) {
    etudiantsSauvegardes.push_back(std::move(*etudiant));
  }

  return uin::DonneesUIN{
      std::move(semestre),
      std::move(etudiantsSauvegardes),
      {std::move(responsable)},
      {std::move(agent)}
  };
}

} // namespace

int main(int argc, char *argv[]) {
  const Options options =
      traiterOptions(std::span{argv, static_cast<std::size_t>(argc)});

  if (options.suite == Suite::Terminer) {
    return EXIT_SUCCESS;
  }

  if (options.suite == Suite::Erreur) {
    return EXIT_FAILURE;
  }

  try {
    if (options.suite == Suite::Carnet) {
      carnet::executerMenu();
      return EXIT_SUCCESS;
    }

    if (options.suite == Suite::Examens) {
      executerPlanningExamens();
      return EXIT_SUCCESS;
    }

    if (options.suite == Suite::Matrice) {
      executerMatrices();
      return EXIT_SUCCESS;
    }

    if (options.suite == Suite::Personnes) {
      executerDemonstrationPersonnes();
      return EXIT_SUCCESS;
    }

    if (options.suite == Suite::Bourses) {
      const auto ueProgrammation =
          std::make_shared<const uin::UE>(
              "UE101", "Programmation C++", 3);

      const auto ueAlgorithmique =
          std::make_shared<const uin::UE>(
              "UE102", "Algorithmique", 4);

      const auto ueMathematiques =
          std::make_shared<const uin::UE>(
              "UE103", "Mathématiques", 10);

      const auto ueReseaux =
          std::make_shared<const uin::UE>(
              "UE104", "Réseaux informatiques", 13);

      std::vector<uin::Etudiant> etudiants;

      // Profil 1 : moyenne et crédits suffisants.
      etudiants.push_back(uin::Etudiant{
          uin::Identite{"ETU2026-001", "ISSA", "AMADOU"},
          {
              {ueProgrammation, uin::Note{16.0}},
              {ueAlgorithmique, uin::Note{15.0}},
              {ueMathematiques, uin::Note{17.0}},
              {ueReseaux, uin::Note{16.0}}
          }
      });

      // Profil 2 : moyenne insuffisante.
      etudiants.push_back(uin::Etudiant{
          uin::Identite{"ETU2026-002", "DIALLO", "MOUSSA"},
          {
              {ueProgrammation, uin::Note{11.0}},
              {ueAlgorithmique, uin::Note{12.0}},
              {ueMathematiques, uin::Note{13.0}},
              {ueReseaux, uin::Note{12.0}}
          }
      });

      // Profil 3 : crédits insuffisants.
      etudiants.push_back(uin::Etudiant{
          uin::Identite{"ETU2026-003", "MAIGA", "FATIMA"},
          {
              {ueProgrammation, uin::Note{16.0}},
              {ueAlgorithmique, uin::Note{15.0}}
          }
      });

      uin::bourses::executerMenu(etudiants);
      return EXIT_SUCCESS;
    }

    if (!options.fichierDonnees.empty()) {
      const uin::DonneesUIN donnees =
          uin::Persistence::chargerJSON(options.fichierDonnees);

      afficherDonnees(donnees);

      if (!options.fichierCSV.empty()) {
        uin::Persistence::exporterCSV(
            donnees, options.fichierCSV);

        std::println(
            "\nExport CSV effectué : {}",
            options.fichierCSV.string());
      }

      return EXIT_SUCCESS;
    }

    if (!options.fichierCSV.empty()) {
      std::cerr
          << "Erreur : --export-csv nécessite aussi --donnees.\n";
      return EXIT_FAILURE;
    }

    uin::DonneesUIN donnees = executerGestionNotes();

    if (!options.fichierSauvegarde.empty()) {
      uin::Persistence::sauvegarderJSON(
          donnees, options.fichierSauvegarde);

      std::println(
          "\nSauvegarde JSON effectuée : {}",
          options.fichierSauvegarde.string());
    }

    if (!options.fichierCSV.empty()) {
      uin::Persistence::exporterCSV(
          donnees, options.fichierCSV);

      std::println(
          "\nExport CSV effectué : {}",
          options.fichierCSV.string());
    }

  } catch (const uin::SaisieInterrompue &erreur) {
    std::cerr << '\n' << erreur.what() << '\n';
    return 2;

  } catch (const uin::ErreurUIN &erreur) {
    std::cerr << "\nErreur UIN : " << erreur.what() << '\n';
    return EXIT_FAILURE;

  } catch (const std::exception &erreur) {
    std::cerr << "\nErreur : " << erreur.what() << '\n';
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}
