#pragma once

#include <iostream>
#include <unordered_map>

#include "exceptions/KitchenException.hpp"
#include "encapsulation/condition_variable/ConditionVariable.hpp"

namespace plazza {

enum class Ingredient {
    Dough, Tomato, Gruyere, Ham, Mushrooms, Steak, Eggplant, GoatCheese, ChiefLove
};

class PizzaIngredients 
{
    public:
        PizzaIngredients();
        ~PizzaIngredients() = default;

        void refillStocks(ConditionVariable &stock);

        void consumeIngredients(const Ingredient &ingredient_name);
        bool haveIngredient(const Ingredient &ingredient_name);
    private:
        std::unordered_map<Ingredient, size_t> _ingredients;
};

};
