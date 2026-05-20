add_library(cli_lib
    ReceptionCLI.cpp
    WakeableCin.cpp
)

target_include_directories(cli_lib PUBLIC
    ${PROJECT_SOURCE_DIR}/include
    ${PROJECT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}
)
