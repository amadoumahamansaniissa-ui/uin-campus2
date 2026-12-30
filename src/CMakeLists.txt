# Bibliothèque métier UIN-Campus
add_library(uincampus_core
    version.cpp
    carnet.cpp
    regles.cpp
    calculs.cpp
    saisie.cpp
    note.cpp
    ue.cpp
    etudiant.cpp
    personne.cpp
    enseignant.cpp
    administratif.cpp
    examen.cpp
    evaluation.cpp
    semestre.cpp
    matrice.cpp
)

# Alias public de la bibliothèque
add_library(uin::core ALIAS uincampus_core)

# Le projet utilisateur doit également utiliser C++23
target_compile_features(uincampus_core PUBLIC cxx_std_23)

target_include_directories(uincampus_core
    PUBLIC
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${PROJECT_BINARY_DIR}/generated>
        $<INSTALL_INTERFACE:include>
)

# En-têtes précompilés
target_precompile_headers(uincampus_core PRIVATE
    <algorithm>
    <array>
    <cassert>
    <cmath>
    <cstddef>
    <iostream>
    <numeric>
    <sstream>
    <span>
    <string>
    <string_view>
    <vector>
)

target_link_libraries(uincampus_core
    PRIVATE uincampus_options
)
