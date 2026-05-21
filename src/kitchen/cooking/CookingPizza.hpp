#pragma once

#include <unordered_map>
#include <string>
#include <vector>

#include "ingredients/Ingredients.hpp"

namespace plazza {

struct PizzaRecipe {
    std::unordered_map<Ingredient, size_t> ingredients;
    size_t cooking_time;
};

const inline std::unordered_map<std::string, PizzaRecipe> Pizzas {
    { "Margarita", { {{Ingredient::Dough, 1}, {Ingredient::Tomato, 1}, {Ingredient::Gruyere, 1}}, 1 } },
    { "Regina",    { {{Ingredient::Dough, 1}, {Ingredient::Tomato, 1}, {Ingredient::Gruyere, 1},
    {Ingredient::Ham, 1}, {Ingredient::Mushrooms, 1}}, 2 } },
    { "Americana", { {{Ingredient::Dough, 1}, {Ingredient::Tomato, 1}, {Ingredient::Gruyere, 1}, 
    {Ingredient::Steak, 1}}, 2 } },
    { "Fantasia",  { {{Ingredient::Dough, 1}, {Ingredient::Tomato, 1}, {Ingredient::Eggplant, 1}, {Ingredient::GoatCheese, 1},
    {Ingredient::ChiefLove, 1}}, 4 } }
};

class CookingPizza {
public:
    static bool cook_pizza();
};

}