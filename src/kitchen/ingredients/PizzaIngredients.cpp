#include "PizzaIngredients.hpp"
#include "encapsulation/condition_variable/ConditionVariable.hpp"
#include <sstream>

namespace plazza {

constexpr size_t STOCK_MAX = 5;

static std::unordered_map<Ingredient, size_t> fillStock() {
    return {
        {Ingredient::Dough, STOCK_MAX},
        {Ingredient::Tomato, STOCK_MAX},
        {Ingredient::Gruyere, STOCK_MAX},
        {Ingredient::Ham, STOCK_MAX},
        {Ingredient::Mushrooms, STOCK_MAX},
        {Ingredient::Steak, STOCK_MAX},
        {Ingredient::Eggplant, STOCK_MAX},
        {Ingredient::GoatCheese, STOCK_MAX},
        {Ingredient::ChiefLove, STOCK_MAX}
    };
}

PizzaIngredients::PizzaIngredients() {
    _ingredients = fillStock();
}

void PizzaIngredients::refillStocks(ConditionVariable &stock) {
    for (auto &i : _ingredients) {
        if (i.second < STOCK_MAX)
            i.second++;
    }
    stock.notifyAll();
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
