#pragma once

#include <iostream>
#include <unordered_map>

#include "exceptions/KitchenException.hpp"

namespace plazza {

enum class Ingredient {
    Dough, Tomato, Gruyere, Ham, Mushrooms, Steak, Eggplant, GoatCheese, ChiefLove
};

class PizzaIngredients 
{
    public:
        PizzaIngredients();
        ~PizzaIngredients() = default;

        void refillStocks();

        bool consume_ingredients(const std::string ingredient_name, const size_t quantity);
    private:
        std::unordered_map<Ingredient, size_t> _ingredients;
};

};
