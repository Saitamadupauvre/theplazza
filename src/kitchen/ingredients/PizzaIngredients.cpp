#include "PizzaIngredients.hpp"
#include "cooking/CookingPizza.hpp"

namespace plazza {

static Ingredient stringToIngredient(const std::string& name) {
    if (name == "dough") return Ingredient::Dough;
    if (name == "tomato") return Ingredient::Tomato;
    if (name == "gruyere") return Ingredient::Gruyere;
    if (name == "ham") return Ingredient::Ham;
    if (name == "mushrooms") return Ingredient::Mushrooms;
    if (name == "steak") return Ingredient::Steak;
    if (name == "eggplant") return Ingredient::Eggplant;
    if (name == "goat_cheese") return Ingredient::GoatCheese;
    if (name == "chief_love") return Ingredient::ChiefLove;
    
    throw KitchenException("Unknown ingredient name: " + name);
}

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

void PizzaIngredients::refillStocks() {
    _ingredients = fillStock(); 
}

bool PizzaIngredients::consume_ingredients(const std::string ingredient_name, const size_t quantity) {
    Ingredient type = stringToIngredient(ingredient_name);
    
    auto it = _ingredients.find(type);
    if (it == _ingredients.end()) {
        throw KitchenException("Ingredient not found in stock map.");
    }

    if (it->second < quantity) {
        std::cout << "Not enough " << ingredient_name << " quantity" << std::endl;
        return false;
    }
    it->second -= quantity;
    return true;
}

}
