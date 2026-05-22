#include "cooking/CookingPizza.hpp"

namespace plazza {

bool CookingPizza::cookPizza(std::string pizza_name, PizzaIngredients &kitchen_stock)
{
    auto pizza_type = Pizzas.find(pizza_name);

    if (pizza_type == Pizzas.end())
        throw KitchenException("Pizza type not found in recipe book");
    
    auto &recipe = pizza_type->second;
    for (auto &ingredient : recipe.ingredients) {
        if (!kitchen_stock.haveIngredient(ingredient))
            return false;
    }
    for (auto &ingredient : recipe.ingredients)
        kitchen_stock.consumeIngredients(ingredient);

    return true; 
}

};
