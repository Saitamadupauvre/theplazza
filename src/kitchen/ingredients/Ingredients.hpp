#pragma once

#include <iostream>
#include <unordered_map>

#include "exceptions/KitchenException.hpp"

namespace plazza {

class Ingredients 
{
    public:
        Ingredients();
        ~Ingredients() = default;

        void refill_stocks();

        bool consume_ingredients(const std::string ingredient_name, const size_t quantity);
    private:
        std::unordered_map<std::string, size_t> _ingredients;
};

};
