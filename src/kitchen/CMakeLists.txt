add_library(kitchen_lib
    Kitchen.cpp
    ingredients/PizzaIngredients.cpp
    cooks/Cook.cpp
)

target_include_directories(kitchen_lib PUBLIC
    ${PROJECT_SOURCE_DIR}/include
    ${PROJECT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_options(kitchen_lib PRIVATE
    -W
    -Wall
    -Wextra
)
