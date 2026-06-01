#include "cooks/Cook.hpp"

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

bool Cook::cookPizza(Pizza &pizza_to_cook, PizzaIngredients &kitchen_stock, Mutex &stock_mutex) {
    auto pizza_type = Pizzas.find(pizza_to_cook.type);

    if (pizza_type == Pizzas.end())
        throw KitchenException("Pizza type not found in recipe book");

    auto &recipe = pizza_type->second;
    if (!consumeIngredients(recipe, kitchen_stock, stock_mutex))
        return false;
    {
        ScopedLock scoped_lock(_cook_mutex);
        _status = CookStatus::COOKING;
        _current_pizza = pizza_to_cook;
    }
    Clock::sleep_for(Duration::fromSecondsWithMultiplier(static_cast<double>(recipe.cooking_time), _time_multiplier));
    {
        ScopedLock scoped_lock(_cook_mutex);
        _status = CookStatus::IDLE;
    }
    return true;
}

void Cook::run(bool &is_running, ConditionVariable &stock, Mutex &mutex_stock,
    PizzaIngredients &kitchen_stock) {
    while (is_running) {
        auto pizza = _commands.pop();
        if (pizza.id == 0) {
            break;
        }

        try {
            if (!cookPizza(pizza, kitchen_stock, mutex_stock)) {
                std::unique_lock<std::mutex> stock_lock(mutex_stock.getOriginMutex());
                stock.wait(stock_lock);
                _commands.push(pizza);
                continue;
            }

            _completed.push(pizza);
        } catch (const std::exception &) {
            _commands.push(pizza);
        }
    }
}

};
