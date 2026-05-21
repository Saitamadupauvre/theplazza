add_library(parser_lib
    config_parser/ConfigParser.cpp
    number_parser/NumberParser.cpp
    command_parser/CommandParser.cpp
)

target_include_directories(parser_lib PUBLIC
    ${PROJECT_SOURCE_DIR}/include
    ${PROJECT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}
)
