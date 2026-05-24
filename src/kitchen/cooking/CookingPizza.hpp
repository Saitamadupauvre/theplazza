#pragma once

#include <unordered_map>
#include <string>
#include <vector>

#include "ingredients/PizzaIngredients.hpp"
#include "exceptions/KitchenException.hpp"
#include "encapsulation/mutex/scoped_lock/ScopedLock.hpp"

#include "encapsulation/condition_variable/ConditionVariable.hpp"
#include <chrono>

#include "models/Pizza.hpp"

namespace plazza {

struct PizzaRecipe {
    std::vector<Ingredient> ingredients;
    size_t cooking_time;
};

struct CookAttribute {
    ConditionVariable timer;
    Mutex mutex;
};

const inline std::unordered_map<PizzaType, PizzaRecipe> Pizzas {
    { PizzaType::Margarita, { {Ingredient::Dough, Ingredient::Tomato, Ingredient::Gruyere}, 1 } },
    { PizzaType::Regina,    { {Ingredient::Dough, Ingredient::Tomato, Ingredient::Gruyere, Ingredient::Ham, Ingredient::Mushrooms}, 2 } },
    { PizzaType::Americana, { {Ingredient::Dough, Ingredient::Tomato, Ingredient::Gruyere, Ingredient::Steak}, 2 } },
    { PizzaType::Fantasia,  { {Ingredient::Dough, Ingredient::Tomato, Ingredient::Eggplant, Ingredient::GoatCheese, Ingredient::ChiefLove}, 4 } },
};

class CookingPizza {
public:
    static bool cookPizza(PizzaType pizza_name, PizzaIngredients &kitchen_stock, CookAttribute &cook_attributes);
};

};
