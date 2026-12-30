#include "uincampus/note_csv.hpp"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <vector>

int main() {
  const auto chemin =
      std::filesystem::temp_directory_path() / "notes_inf201.csv";

  const std::vector<uin::NoteCsv> notes{
      {"UIN-2026-001", "Aïssata Moussa", "INF201", uin::Note{14.5}},
      {"UIN-2026-002", "Issa \"le major\" Hama", "INF201", uin::Note{17.0}},
      {"UIN-2026-003", "Mariama Issoufou", "INF201", uin::Note{9.75}},
  };

  try {
    uin::NoteCsvIO::ecrire(chemin, notes);

    {
      std::ofstream ajout{chemin, std::ios::app | std::ios::binary};
      if (!ajout) {
        std::cerr << "Impossible d'ajouter les lignes invalides.\n";
        return 1;
      }

      ajout << "UIN-2026-004;Hawa Souley;INF201;abc\n"
            << "UIN-2026-005;\"Abdou;INF201;12\n"
            << "UIN-2026-006;Ibrahim Garba;INF201\n";
    }

    const auto resultat = uin::NoteCsvIO::lire(chemin);

    std::cout << resultat.notes.size() << " note(s) valide(s) :\n";
    for (const auto& note : resultat.notes) {
      std::cout << note.matricule << " " << note.nom << " "
                << note.note.valeur() << '\n';
    }

    std::cout << resultat.erreurs.size() << " erreur(s) :\n";
    for (const auto& erreur : resultat.erreurs) {
      std::cout << "ligne " << erreur.ligne << " : "
                << erreur.message << '\n';
    }

    return resultat.notes.size() == 3 && resultat.erreurs.size() == 3 ? 0 : 1;
  } catch (const std::exception& erreur) {
    std::cerr << "Erreur : " << erreur.what() << '\n';
    return 1;
  }
}
