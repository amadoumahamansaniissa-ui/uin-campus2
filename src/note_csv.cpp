#include "uincampus/note_csv.hpp"

#include <algorithm>
#include <cstddef>
#include <fstream>
#include <iomanip>
#include <locale>
#include <sstream>
#include <stdexcept>
#include <string_view>
#include <system_error>
#include <vector>
#include <utility>

namespace uin {
namespace {

constexpr std::string_view BOM = "\xEF\xBB\xBF";
constexpr std::string_view ENTETE = "matricule;nom;ue;note";

std::string protegerChamp(std::string_view champ) {
  if (champ.find_first_of(";\"\r\n") == std::string_view::npos) {
    return std::string{champ};
  }

  std::string resultat{"\""};
  for (const char caractere : champ) {
    if (caractere == '"') {
      resultat += "\"\"";
    } else {
      resultat += caractere;
    }
  }
  resultat += '"';
  return resultat;
}

std::vector<std::string> separerChamps(std::string_view ligne) {
  std::vector<std::string> champs;
  std::string champ;
  bool entreGuillemets = false;

  for (std::size_t i = 0; i < ligne.size(); ++i) {
    const char caractere = ligne[i];

    if (caractere == '"') {
      if (entreGuillemets && i + 1 < ligne.size() &&
          ligne[i + 1] == '"') {
        champ += '"';
        ++i;
      } else {
        entreGuillemets = !entreGuillemets;
      }
    } else if (caractere == ';' && !entreGuillemets) {
      champs.push_back(std::move(champ));
      champ.clear();
    } else {
      champ += caractere;
    }
  }

  if (entreGuillemets) {
    throw std::invalid_argument("Guillemets CSV non fermes");
  }

  champs.push_back(std::move(champ));
  return champs;
}

double convertirNote(std::string valeur) {
  for (char& caractere : valeur) {
    if (caractere == ',') {
      caractere = '.';
    }
  }

  std::istringstream flux{valeur};
  flux.imbue(std::locale::classic());

  double resultat{};
  flux >> resultat;
  if (!flux || !flux.eof()) {
    throw std::invalid_argument("Note numerique invalide");
  }
  return resultat;
}

} // namespace

ResultatLectureCsv NoteCsvIO::lire(const std::filesystem::path& fichier) {
  std::ifstream flux{fichier, std::ios::binary};
  if (!flux) {
    throw std::runtime_error("Impossible d'ouvrir le fichier CSV");
  }

  ResultatLectureCsv resultat;
  std::string ligne;

  if (!std::getline(flux, ligne)) {
    resultat.erreurs.push_back({1, "Fichier CSV vide"});
    return resultat;
  }

  if (ligne.starts_with(BOM)) {
    ligne.erase(0, BOM.size());
  }
  if (!ligne.empty() && ligne.back() == '\r') {
    ligne.pop_back();
  }

  if (ligne != ENTETE) {
    throw std::runtime_error("En-tête CSV inattendu");
  }

  std::size_t numeroLigne = 1;
  while (std::getline(flux, ligne)) {
    ++numeroLigne;
    if (!ligne.empty() && ligne.back() == '\r') {
      ligne.pop_back();
    }

    try {
      const auto champs = separerChamps(ligne);
      if (champs.size() != 4) {
        throw std::invalid_argument(
            "La ligne doit contenir exactement quatre champs");
      }
      if (champs[0].empty() || champs[1].empty() || champs[2].empty()) {
        throw std::invalid_argument(
            "Matricule, nom et code UE sont obligatoires");
      }

      const auto note = Note::essayer(convertirNote(champs[3]));
      if (!note) {
        throw std::invalid_argument(note.error());
      }

      resultat.notes.push_back({champs[0], champs[1], champs[2], *note});
    } catch (const std::exception& erreur) {
      resultat.erreurs.push_back({numeroLigne, erreur.what()});
    }
  }

  if (flux.bad()) {
    throw std::runtime_error("Erreur pendant la lecture du fichier CSV");
  }
  return resultat;
}

void NoteCsvIO::ecrire(const std::filesystem::path& fichier,
                       const std::vector<NoteCsv>& notes) {
  auto temporaire = fichier;
  temporaire += ".tmp";

  {
    std::ofstream flux{temporaire, std::ios::binary | std::ios::trunc};
    if (!flux) {
      throw std::runtime_error(
          "Impossible de creer le fichier temporaire CSV");
    }

    flux << BOM << ENTETE << '\n';
    for (const auto& note : notes) {
      std::ostringstream valeur;
      valeur.imbue(std::locale::classic());
      valeur << std::fixed << std::setprecision(2) << note.note.valeur();
      std::string texteNote = valeur.str();
      std::replace(texteNote.begin(), texteNote.end(), '.', ',');

      flux << protegerChamp(note.matricule) << ';'
           << protegerChamp(note.nom) << ';'
           << protegerChamp(note.codeUE) << ';'
           << texteNote << '\n';
    }

    flux.flush();
    if (!flux) {
      throw std::runtime_error("Erreur pendant l'ecriture du CSV");
    }
  }

  std::error_code erreur;
  std::filesystem::rename(temporaire, fichier, erreur);
  if (erreur) {
    std::filesystem::remove(temporaire);
    throw std::runtime_error(
        "Impossible de remplacer le fichier CSV : " + erreur.message());
  }
}

} // namespace uin
