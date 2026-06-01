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
        return false;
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
        Pizza pizza;
        if (!_commands.tryPop(pizza)) {
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
            continue;
        }
        if (pizza.id == 0)
            break;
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

const std::string Cook::pizzaTypeToString(PizzaType &type) {
    switch (type) {
        case PizzaType::Margarita: return "Margarita";
        case PizzaType::Regina: return "Regina";
        case PizzaType::Fantasia: return "Fantasia";
        case PizzaType::Americana : return "Americana";
    }
    return "Unknown";
}

const std::string Cook::pizzaSizeToString(PizzaSize &size) {
    switch (size) {
        case PizzaSize::S: return "S";
        case PizzaSize::M: return "M";
        case PizzaSize::L: return "L";
        case PizzaSize::XL: return "XL";
        case PizzaSize::XXL : return "XXL";
    }
    return "Unknown";
}

const std::string Cook::getStatusString() {
    ScopedLock scoped_lock(_cook_mutex);
    
    if (_status == CookStatus::IDLE)
        return "IDLE";
        
    return "COOKING:" + pizzaTypeToString(_current_pizza.type) + ":" + pizzaSizeToString(_current_pizza.size);
}

};
