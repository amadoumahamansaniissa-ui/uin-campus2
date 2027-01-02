#pragma once
#include "uincampus/attribution.hpp"
#include "uincampus/bourses.hpp"

namespace uin::bourses {

// Transforme les candidatures éligibles (BRS-03) en postulants à classer (BRS-04)
std::vector<Postulant> postulantsEligibles(const GestionBourses& gestion,
                                           std::string_view idProgramme,
                                           const std::vector<Etudiant>& etudiants);

} // namespace uin::bourses
