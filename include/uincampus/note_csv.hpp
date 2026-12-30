#pragma once

#include "uincampus/note.hpp"

#include <filesystem>
#include <string>
#include <vector>

namespace uin {

struct NoteCsv {
  std::string matricule;
  std::string nom;
  std::string codeUE;
  Note note;
};

struct ErreurCsv {
  std::size_t ligne;
  std::string message;
};

struct ResultatLectureCsv {
  std::vector<NoteCsv> notes;
  std::vector<ErreurCsv> erreurs;
};

class NoteCsvIO {
public:
  [[nodiscard]] static ResultatLectureCsv lire(
      const std::filesystem::path& fichier);

  static void ecrire(
      const std::filesystem::path& fichier,
      const std::vector<NoteCsv>& notes);
};

} // namespace uin
