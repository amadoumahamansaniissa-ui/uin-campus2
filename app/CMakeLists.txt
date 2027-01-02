# Application principale UIN-Campus
add_executable(uin-campus main.cpp)

target_link_libraries(uin-campus
    PRIVATE
        uin::core
        uin::bourses
        uincampus_options
)
