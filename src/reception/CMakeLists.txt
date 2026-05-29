add_library(reception_lib
    Reception.cpp
    Reception.hpp
)

target_include_directories(reception_lib PUBLIC
    ${PROJECT_SOURCE_DIR}/include
    ${PROJECT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(reception_lib PUBLIC ipc_lib)

target_compile_options(reception_lib PRIVATE
    -W
    -Wall
    -Wextra
)
