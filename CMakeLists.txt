cmake_minimum_required(VERSION 3.25)

project(UINCampus
    VERSION 0.1.0
    DESCRIPTION "Gestion des notes et du cursus universitaire UIN-Campus"
    LANGUAGES CXX
)

option(UIN_ACTIVER_SANITIZERS "Activer les sanitizers" ON)

include(cmake/Options.cmake)

include(FetchContent)

FetchContent_Declare(
    nlohmann_json
    URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

FetchContent_MakeAvailable(nlohmann_json)

add_subdirectory(src)
add_subdirectory(modules/bourses)
add_subdirectory(app)

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/CMakeLists.txt")
    enable_testing()
    add_subdirectory(tests)
endif()
configure_file(${PROJECT_SOURCE_DIR}/cmake/config.hpp.in ${PROJECT_BINARY_DIR}/generated/uincampus/config.hpp)
