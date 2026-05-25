#include "PizzaIngredients.hpp"
#include "encapsulation/condition_variable/ConditionVariable.hpp"

namespace plazza {

static std::unordered_map<Ingredient, size_t> fillStock() {
    return {
        {Ingredient::Dough, 5},
        {Ingredient::Tomato, 5},
        {Ingredient::Gruyere, 5},
        {Ingredient::Ham, 5},
        {Ingredient::Mushrooms, 5},
        {Ingredient::Steak, 5},
        {Ingredient::Eggplant, 5},
        {Ingredient::GoatCheese, 5},
        {Ingredient::ChiefLove, 5}
    };
}

PizzaIngredients::PizzaIngredients() {
    _ingredients = fillStock();
}

void PizzaIngredients::refillStocks(ConditionVariable &stock) {
    stock.notifyAll();
    _ingredients = fillStock(); 
}

bool PizzaIngredients::haveIngredient(const Ingredient &ingredient_name) {
    auto it = _ingredients.find(ingredient_name);
    if (it == _ingredients.end()) {
        throw KitchenException("Ingredient not found in stock map.");
    }

    if (it->second < 1) {
        std::cout << "Not enough ingredient for this recipe" << std::endl;
        return false;
    }
    return true;
}

void PizzaIngredients::consumeIngredients(const Ingredient &ingredient_name) {
    _ingredients.at(ingredient_name)--;
}

}
