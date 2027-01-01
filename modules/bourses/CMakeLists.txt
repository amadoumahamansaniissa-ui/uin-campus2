
add_library(uincampus_bourses
    src/bourses.cpp
)

add_library(uin::bourses ALIAS uincampus_bourses)

target_compile_features(uincampus_bourses PUBLIC cxx_std_23)

target_include_directories(uincampus_bourses
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(uincampus_bourses
    PUBLIC
        uin::core
        uincampus_options
        nlohmann_json::nlohmann_json
)
