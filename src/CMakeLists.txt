add_subdirectory(core)
add_subdirectory(parser)
add_subdirectory(cli)
add_subdirectory(kitchen)
add_subdirectory(ipc)
add_subdirectory(reception)

add_executable(${BINARY_NAME} main.cpp)

set_target_properties(${BINARY_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}
)

target_link_libraries(${BINARY_NAME} PRIVATE
    plazza_lib
    parser_lib
    cli_lib
    ipc_lib
    reception_lib
    kitchen_lib
)

target_compile_options(${BINARY_NAME} PRIVATE
    -W
    -Wall
    -Wextra
)
