
#pragma once

#include "uincampus/administratif.hpp"
#include "uincampus/enseignant.hpp"
#include "uincampus/etudiant.hpp"
#include "uincampus/semestre.hpp"

#include <filesystem>
#include <vector>

namespace uin {

struct DonneesUIN {
    Semestre semestre;
    std::vector<Etudiant> etudiants;
    std::vector<Enseignant> enseignants;
    std::vector<Administratif> administratifs;
};

class Persistence {
public:
    static constexpr int VERSION_FORMAT = 1;

    [[nodiscard]]
    static DonneesUIN chargerJSON(
        const std::filesystem::path& fichier
    );

    static void sauvegarderJSON(
        const DonneesUIN& donnees,
        const std::filesystem::path& fichier
    );

    static void exporterCSV(
        const DonneesUIN& donnees,
        const std::filesystem::path& fichier
    );
};

} // namespace uin
