add_library(plazza_lib
    Plazza.cpp
    Plazza.hpp
)

target_include_directories(plazza_lib PUBLIC
    ${PROJECT_SOURCE_DIR}/include
    ${PROJECT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_options(plazza_lib PRIVATE
    -W
    -Wall
    -Wextra
)
