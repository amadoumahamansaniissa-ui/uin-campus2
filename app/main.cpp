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

enum class Suite { Continuer, Terminer, Erreur, Carnet };

void afficherAide() {
  std::println("UIN-Campus - Système de gestion académique");
  std::println("Utilisation : uin-campus [option]");
  std::println("");
  std::println("Options disponibles :");
  std::println("  --version  Afficher la version");
  std::println("  --aide     Afficher cette aide");
  std::println("  --carnet   Ouvrir le carnet de notes TP4");
}

Suite traiterOptions(std::span<char *> arguments) {
  if (arguments.size() <= 1) {
    return Suite::Continuer;
  }

  const auto options = arguments.subspan(1);
  const std::string_view option{options.front()};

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

  std::cerr << "Option inconnue : " << option << '\n';
  std::cerr << "Utilisez --aide pour afficher les options.\n";

  return Suite::Erreur;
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
    executerGestionNotes();
  } catch (const std::exception &erreur) {
    std::cerr << "\nErreur : " << erreur.what() << '\n';
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}
