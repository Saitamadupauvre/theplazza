add_library(parser_lib
    config_parser/ConfigParser.cpp
    config_parser/ConfigParser.hpp
    number_parser/NumberParser.cpp
    number_parser/NumberParser.hpp
)

target_include_directories(parser_lib PUBLIC
    ${PROJECT_SOURCE_DIR}/include
    ${PROJECT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}
)
