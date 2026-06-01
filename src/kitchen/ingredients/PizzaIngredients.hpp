#pragma once

#include <iostream>
#include <unordered_map>
#include <string>

#include "exceptions/KitchenException.hpp"
#include "encapsulation/condition_variable/ConditionVariable.hpp"

namespace plazza {

enum class Ingredient {
    Dough, Tomato, Gruyere, Ham, Mushrooms, Steak, Eggplant, GoatCheese, ChiefLove
};

class PizzaIngredients 
{
    public:
        /**
         * @brief Construct a new Pizza Ingredients object
         * 
         * Fill ingredient stock for the beginning
         */
        explicit PizzaIngredients();
        ~PizzaIngredients() = default;

        /**
         * @brief Refill stock
         * 
         * Every N seconds the stock of ingredient should be refilled
         * @param stock 
         */
        void refillStocks(ConditionVariable &stock);

        /**
         * @brief Consume one ingredient from stock
         * @param ingredient_name 
         */
        void consumeIngredients(const Ingredient &ingredient_name);

        /**
         * @brief Check the ingredient is available
         * 
         * @param ingredient_name 
         * @return true 
         * @return false 
         */
        bool haveIngredient(const Ingredient &ingredient_name);
        std::string toString() const;
    private:
        std::unordered_map<Ingredient, size_t> _ingredients;
};

};
