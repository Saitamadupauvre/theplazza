cmake_minimum_required(VERSION 3.20)

set(BINARY_NAME plazza CACHE STRING "Name of the executable target")

project(
    ${BINARY_NAME}
    VERSION 1.0
    LANGUAGES CXX
)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)


add_subdirectory(src)

target_include_directories(${BINARY_NAME} PRIVATE
    ${PROJECT_SOURCE_DIR}/include
    ${PROJECT_SOURCE_DIR}/src
)

target_compile_options(${BINARY_NAME} PRIVATE
    -W
    -Wall
    -Wextra
)
