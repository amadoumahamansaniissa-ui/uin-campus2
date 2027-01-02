#include "uincampus/liaison.hpp"

namespace uin::bourses {

std::vector<Postulant> postulantsEligibles(const GestionBourses& gestion,
                                           std::string_view idProgramme,
                                           const std::vector<Etudiant>& etudiants) {
    std::vector<Postulant> postulants;
    for (const auto& candidature : gestion.candidatures()) {
        if (candidature.identifiantProgramme != idProgramme) {
            continue;
        }
        if (!gestion.evaluer(candidature.identifiant, etudiants).eligible) {
            continue;
        }
        for (const Etudiant& e : etudiants) {
            if (e.matricule() == candidature.matriculeEtudiant) {
                const double moyenne = e.aDesResultats() ? e.moyenne() : 0.0;
                postulants.push_back({candidature.matriculeEtudiant, moyenne});
            }
        }
    }
    return postulants;
}

} // namespace uin::bourses
