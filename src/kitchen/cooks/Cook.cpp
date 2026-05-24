#include "cooks/Cook.hpp"

namespace plazza {

static bool consume_ingredients(const PizzaRecipe &recipe, PizzaIngredients &kitchen_stock,
    Mutex &mutex)
{
    ScopedLock scoped_lock(mutex);
    for (auto &ingredient : recipe.ingredients) {
        if (!kitchen_stock.haveIngredient(ingredient))
            return false;
    }
    for (auto &ingredient : recipe.ingredients)
        kitchen_stock.consumeIngredients(ingredient);
    return true;
}

bool Cook::cookPizza(PizzaType pizza_name, PizzaIngredients &kitchen_stock) {
    auto pizza_type = Pizzas.find(pizza_name);

    if (pizza_type == Pizzas.end())
        throw KitchenException("Pizza type not found in recipe book");
    
    auto &recipe = pizza_type->second;
    if (!consume_ingredients(recipe, kitchen_stock, _lock))
        return false;

    std::unique_lock<std::mutex> lock(_lock.getOriginMutex());

    return _timer.isTimeElapsed(lock, std::chrono::seconds(recipe.cooking_time));
}

};
