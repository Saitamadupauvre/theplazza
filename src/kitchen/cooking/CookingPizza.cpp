#include "cooking/CookingPizza.hpp"

namespace plazza {

static bool consume_ingredients(const PizzaRecipe &recipe, PizzaIngredients &kitchen_stock,
    CookAttribute &cook_attributes)
{
    ScopedLock scoped_lock(cook_attributes.mutex);
    for (auto &ingredient : recipe.ingredients) {
        if (!kitchen_stock.haveIngredient(ingredient))
            return false;
    }
    for (auto &ingredient : recipe.ingredients)
        kitchen_stock.consumeIngredients(ingredient);
    return true;
}

bool CookingPizza::cookPizza(PizzaType pizza_name, PizzaIngredients &kitchen_stock,
    CookAttribute &cook_attributes)
{
    auto pizza_type = Pizzas.find(pizza_name);

    if (pizza_type == Pizzas.end())
        throw KitchenException("Pizza type not found in recipe book");
    
    auto &recipe = pizza_type->second;
    if (!consume_ingredients(recipe, kitchen_stock, cook_attributes))
        return false;

    std::unique_lock<std::mutex> lock(cook_attributes.mutex.getOriginMutex());

    return cook_attributes.timer.isTimeElapsed(lock, std::chrono::seconds(recipe.cooking_time));
}

};
