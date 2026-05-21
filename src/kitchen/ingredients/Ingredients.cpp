#include "Ingredients.hpp"

namespace plazza {

static std::unordered_map<std::string, size_t> fill_stock() {
    return std::unordered_map<std::string, size_t>(
        {
            {"dough", 5}, {"tomato", 5}, {"gruyere", 5}, {"ham", 5},
            {"mushrooms", 5}, {"steak", 5}, {"eggplant", 5}, {"goat_cheese", 5},
            {"chief_love", 5}
        }
    );
}

Ingredients::Ingredients() {
    _ingredients = fill_stock();
}

void Ingredients::refill_stocks() {
    _ingredients = fill_stock();
}

bool Ingredients::consume_ingredients(const std::string ingredient_name,
    const size_t quantity) {
    auto ingredient = _ingredients.find(ingredient_name);

    if (ingredient == _ingredients.end()) {
        throw KitchenException("Trying to pop an unknown ingredient: " + ingredient_name);
    }
    if (ingredient->second < quantity)
        return false;
    ingredient->second = (ingredient->second - quantity > 0) ? ingredient->second - quantity : 0;
    return true;
}

};
