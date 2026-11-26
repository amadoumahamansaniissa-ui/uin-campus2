cmake_minimum_required(VERSION 3.25)

project(UINCampus
    VERSION 0.1.0
    DESCRIPTION "Système de gestion académique de l'UIN"
    LANGUAGES CXX
)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(UIN_ACTIVER_SANITIZERS
    "Activer AddressSanitizer et UBSan"
    OFF
)

# Options communes
include(cmake/Options.cmake)
# Configuration générée automatiquement
file(MAKE_DIRECTORY
    ${PROJECT_BINARY_DIR}/generated/uincampus
)
configure_file(
    cmake/config.hpp.in
    ${PROJECT_BINARY_DIR}/generated/uincampus/config.hpp
    @ONLY
)
# Bibliothèque métier
add_subdirectory(src)

# Application principale
add_subdirectory(app)

# Gestion des répertoires d'installation
include(GNUInstallDirs)

# Outils de configuration des paquets CMake
include(CMakePackageConfigHelpers)

# Nom de la cible installée : uin::core
set_target_properties(uincampus_core PROPERTIES
    EXPORT_NAME core
)

# Installation de la bibliothèque et de ses dépendances
install(TARGETS uincampus_core uincampus_options
    EXPORT UINCampusTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

# Installation de l'application
install(TARGETS uin-campus
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

# Installation des en-têtes publics
install(DIRECTORY include/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

# Installation de l'en-tête généré par CMake
install(FILES
    ${PROJECT_BINARY_DIR}/generated/uincampus/config.hpp
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/uincampus
)
# Export des cibles CMake
install(EXPORT UINCampusTargets
    FILE UINCampusTargets.cmake
    NAMESPACE uin::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/UINCampus
)

# Génération du fichier de configuration du paquet
configure_package_config_file(
    cmake/UINCampusConfig.cmake.in
    ${PROJECT_BINARY_DIR}/UINCampusConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/UINCampus
)

# Génération du fichier de version du paquet
write_basic_package_version_file(
    ${PROJECT_BINARY_DIR}/UINCampusConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

# Installation des fichiers de configuration
install(FILES
    ${PROJECT_BINARY_DIR}/UINCampusConfig.cmake
    ${PROJECT_BINARY_DIR}/UINCampusConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/UINCampus
)
