#pragma once

#include <unordered_map>
#include <string>
#include <vector>

#include "ingredients/PizzaIngredients.hpp"
#include "exceptions/KitchenException.hpp"

namespace plazza {

struct PizzaRecipe {
    std::vector<Ingredient> ingredients;
    size_t cooking_time;
};

const inline std::unordered_map<std::string, PizzaRecipe> Pizzas {
    { "Margarita", { {Ingredient::Dough, Ingredient::Tomato, Ingredient::Gruyere}, 1 } },
    { "Regina",    { {Ingredient::Dough, Ingredient::Tomato, Ingredient::Gruyere, Ingredient::Ham, Ingredient::Mushrooms}, 2 } },
    { "Americana", { {Ingredient::Dough, Ingredient::Tomato, Ingredient::Gruyere, Ingredient::Steak}, 2 } },
    { "Fantasia",  { {Ingredient::Dough, Ingredient::Tomato, Ingredient::Eggplant, Ingredient::GoatCheese, Ingredient::ChiefLove}, 4 } },
};

class CookingPizza {
public:
    static bool cookPizza(std::string pizza_name, PizzaIngredients &kitchen_stock);
};

}