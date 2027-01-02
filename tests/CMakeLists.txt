add_executable(test_tp20_csv
    tp20_csv.cpp
)

target_link_libraries(test_tp20_csv
    PRIVATE
        uin::core
        uincampus_options
)

add_test(
    NAME tp20_csv
    COMMAND test_tp20_csv
)

add_executable(test_bourses_brs03
    bourses_brs03.cpp
)

target_link_libraries(test_bourses_brs03
    PRIVATE
        uin::bourses
        uin::core
        uincampus_options
)

add_test(
    NAME bourses_brs03
    COMMAND test_bourses_brs03
)
