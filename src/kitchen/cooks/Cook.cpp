#include "cooks/Cook.hpp"

#include <iostream>

namespace plazza {

bool Cook::consumeIngredients(const PizzaRecipe &recipe, PizzaIngredients &kitchen_stock,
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
    if (!consumeIngredients(recipe, kitchen_stock, _lock))
        return false;

    std::cout << "Cook " << _id << " starts " << static_cast<int>(pizza_name) << std::endl;
    Clock::sleep_for(Duration::fromSecondsWithMultiplier(static_cast<double>(recipe.cooking_time), _timeMultiplier));
    std::cout << "Cook " << _id << " finished " << static_cast<int>(pizza_name) << std::endl;
    return true;
}

void Cook::run(bool &is_running, ConditionVariable &stock, Mutex &mutex_stock,
    PizzaIngredients &kitchen_stock) {
    while (is_running) {
        auto pizza = _commands.pop();
        if (pizza.id == 0)
            break;
        if (!cookPizza(pizza.type, kitchen_stock)) {
            std::unique_lock<std::mutex> stock_lock(mutex_stock.getOriginMutex());
            stock.wait(stock_lock);
            _commands.push(pizza);
        }
    }
}

};
