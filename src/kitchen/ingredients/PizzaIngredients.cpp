#include "PizzaIngredients.hpp"
#include "encapsulation/condition_variable/ConditionVariable.hpp"
#include <sstream>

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

    return it->second >= 1;
}

void PizzaIngredients::consumeIngredients(const Ingredient &ingredient_name) {
    _ingredients.at(ingredient_name)--;
}

std::string PizzaIngredients::toString() const {
    std::ostringstream oss;
    auto ingredientToString = [](Ingredient ing) -> std::string {
        switch (ing) {
            case Ingredient::Dough: return "Dough";
            case Ingredient::Tomato: return "Tomato";
            case Ingredient::Gruyere: return "Gruyere";
            case Ingredient::Ham: return "Ham";
            case Ingredient::Mushrooms: return "Mushrooms";
            case Ingredient::Steak: return "Steak";
            case Ingredient::Eggplant: return "Eggplant";
            case Ingredient::GoatCheese: return "Goat Cheese";
            case Ingredient::ChiefLove: return "Chief Love";
        }
        return "Unknown";
    };

    // Keep a stable, readable order
    const Ingredient order[] = {
        Ingredient::Dough,
        Ingredient::Tomato,
        Ingredient::Gruyere,
        Ingredient::Ham,
        Ingredient::Mushrooms,
        Ingredient::Steak,
        Ingredient::Eggplant,
        Ingredient::GoatCheese,
        Ingredient::ChiefLove
    };

    bool first = true;
    for (Ingredient ing : order) {
        auto it = _ingredients.find(ing);
        if (it == _ingredients.end())
            continue;
        if (!first) oss << ", ";
        first = false;
        oss << ingredientToString(ing) << ": " << it->second;
    }

    return oss.str();
}

}
