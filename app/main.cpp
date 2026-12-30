
#include "uincampus/uincampus.hpp"

#include <cstddef>
#include <cstdlib>
#include <exception>
#include <iostream>
#include <print>
#include <span>
#include <string>
#include <string_view>

namespace {

enum class Suite {
  Continuer,
  Terminer,
  Erreur,
  Carnet,
  Examens,
  Matrice,
  Personnes
};

void afficherAide() {
  std::println("UIN-Campus - Système de gestion académique");
  std::println("Utilisation : uin-campus [option]");
  std::println("");
  std::println("Options disponibles :");
  std::println("  --version    Afficher la version");
  std::println("  --aide       Afficher cette aide");
  std::println("  --carnet     Ouvrir le carnet de notes TP4");
  std::println("  --examens    Afficher le planning des examens TP10");
  std::println("  --matrice    Calculer les moyennes pondérées TP11");
  std::println("  --personnes  Démonstration POO TP12");
}

Suite traiterOptions(std::span<char *> arguments) {
  if (arguments.size() <= 1) {
    return Suite::Continuer;
  }

  const std::string_view option{arguments.subspan(1).front()};

  if (option == "--version") {
    std::println("UIN-Campus");
    std::println("Version : {}", uin::version());
    std::println("Compilation : {}", uin::typeCompilation());
    std::println("Compilateur : {}", uin::compilateur());
    return Suite::Terminer;
  }

  if (option == "--aide") {
    afficherAide();
    return Suite::Terminer;
  }

  if (option == "--carnet") {
    return Suite::Carnet;
  }

  if (option == "--examens") {
    return Suite::Examens;
  }

  if (option == "--matrice") {
    return Suite::Matrice;
  }

  if (option == "--personnes") {
    return Suite::Personnes;
  }

  std::cerr << "Option inconnue : " << option << '\n';
  std::cerr << "Utilisez --aide pour afficher les options.\n";

  return Suite::Erreur;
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

void executerDemonstrationPersonnes() {
  std::println("===== TP12 : HÉRITAGE ET POLYMORPHISME =====");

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

  std::println("\nResponsable pédagogique :");
  std::println("Nom complet : {}", responsable.nomComplet());
  std::println("Grade : {}", uin::libelle(responsable.grade()));
  std::println("Spécialité : {}", responsable.specialite());

  std::println("UE assurées :");
  for (const std::string &code : responsable.uesAssurees()) {
    std::println("  - {}", code);
  }

  std::println("\nAgent administratif :");
  std::println("Nom complet : {}", agent.nomComplet());
  std::println("Service : {}", agent.service());
  std::println("Fonction : {}", agent.fonction());

  std::println("\nDémonstration avec une référence Personne :");

  const uin::Personne &personne = responsable;

  std::println("Nom complet via Enseignant : {}", responsable.nomComplet());
  std::println("Nom complet via Personne : {}", personne.nomComplet());

  std::println("\nCette différence illustre le masquage de nomComplet().");
  std::println("Le comportement polymorphique sera étudié au TP13.");
}

void executerGestionNotes() {
  std::println("===== GESTION DES NOTES UNIVERSITAIRES =====");

  const std::string matricule = uin::lireTexteNonVide("Matricule : ");
  const std::string nom = uin::lireTexteNonVide("Nom : ");
  const std::string prenom = uin::lireTexteNonVide("Prénom : ");

  uin::Etudiant etudiant{uin::Identite{
      .matricule = matricule,
      .nom = nom,
      .prenom = prenom,
  }};

  const int nombreUE = uin::lireEntier("Nombre d'UE : ", 1, 20);

  for (int i = 0; i < nombreUE; ++i) {
    std::println("\n========== UE {} ==========", i + 1);

    const std::string code = uin::lireTexteNonVide("Code de l'UE : ");
    const std::string intitule = uin::lireTexteNonVide("Intitulé de l'UE : ");

    const int credits = uin::lireEntier("Nombre de crédits : ", 1, 60);
    const int coefficient =
        uin::lireEntier("Coefficient (0 = crédits) : ", 0, 10);

    const double valeurNote = uin::lireNote("Note sur 20 : ");

    const uin::UE ue = coefficient == 0
                           ? uin::UE{code, intitule, credits}
                           : uin::UE{code, intitule, credits,
                                     static_cast<double>(coefficient)};

    const uin::Note note{valeurNote};
    etudiant.enregistrerResultat(ue, note);
  }

  std::println("\n========== RÉSULTATS ==========");
  std::println("Matricule : {}", etudiant.matricule());
  std::println("Étudiant : {}", etudiant.nomComplet());

  for (const uin::ResultatUE &resultat : etudiant.resultats()) {
    std::println("\nUE : {} - {}", resultat.ue.code(), resultat.ue.intitule());
    std::println("Coefficient : {}", resultat.ue.coefficient());
    std::println("Crédits : {}", resultat.ue.credits());
    std::println("Note : {:.2f}/20", resultat.note.valeur());
    std::println("Résultat : {}",
                 resultat.note.estValidante() ? "Validée" : "Non validée");
  }

  std::println("\nMoyenne générale : {:.2f}/20",
               uin::arrondir(etudiant.moyenne()));
  std::println("Crédits obtenus : {}", etudiant.creditsObtenus());
  std::println("Crédits inscrits : {}", etudiant.creditsInscrits());
  std::println("Mention : {}", uin::libelle(etudiant.mention()));
  std::println("===============================");
}

} // namespace

int main(int argc, char *argv[]) {
  const Suite suite =
      traiterOptions(std::span{argv, static_cast<std::size_t>(argc)});

  if (suite == Suite::Terminer) {
    return EXIT_SUCCESS;
  }

  if (suite == Suite::Erreur) {
    return EXIT_FAILURE;
  }

  if (suite == Suite::Carnet) {
    carnet::executerMenu();
    return EXIT_SUCCESS;
  }

  try {
    if (suite == Suite::Examens) {
      executerPlanningExamens();
      return EXIT_SUCCESS;
    }

    if (suite == Suite::Matrice) {
      executerMatrices();
      return EXIT_SUCCESS;
    }

    if (suite == Suite::Personnes) {
      executerDemonstrationPersonnes();
      return EXIT_SUCCESS;
    }

    executerGestionNotes();
  } catch (const std::exception &erreur) {
    std::cerr << "\nErreur : " << erreur.what() << '\n';
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}
