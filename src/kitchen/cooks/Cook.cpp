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

void Cook::run(bool &is_running, ConditionVariable &stock, Mutex &mutex_stock,
    PizzaIngredients &kitchen_stock) {
    while (is_running) {
        auto pizza = _commands.pop();
        if (!cookPizza(pizza.type, kitchen_stock)) {
            std::unique_lock<std::mutex> stock_lock(mutex_stock.getOriginMutex());
            stock.wait(stock_lock);
        }
    }
}

};
