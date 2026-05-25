#pragma once

#include <unordered_map>
#include <string>
#include <vector>
#include <chrono>

#include "encapsulation/thread/Thread.hpp"
#include "encapsulation/mutex/Mutex.hpp"
#include "ingredients/PizzaIngredients.hpp"
#include "exceptions/KitchenException.hpp"
#include "encapsulation/mutex/scoped_lock/ScopedLock.hpp"
#include "encapsulation/safe_queue/SafeQueue.hpp"

#include "encapsulation/condition_variable/ConditionVariable.hpp"

#include "models/Pizza.hpp"

namespace plazza  {

struct PizzaRecipe {
    std::vector<Ingredient> ingredients;
    size_t cooking_time;
};

const inline std::unordered_map<PizzaType, PizzaRecipe> Pizzas {
    { PizzaType::Margarita, { {Ingredient::Dough, Ingredient::Tomato, Ingredient::Gruyere}, 1 } },
    { PizzaType::Regina,    { {Ingredient::Dough, Ingredient::Tomato, Ingredient::Gruyere, Ingredient::Ham, Ingredient::Mushrooms}, 2 } },
    { PizzaType::Americana, { {Ingredient::Dough, Ingredient::Tomato, Ingredient::Gruyere, Ingredient::Steak}, 2 } },
    { PizzaType::Fantasia,  { {Ingredient::Dough, Ingredient::Tomato, Ingredient::Eggplant, Ingredient::GoatCheese, Ingredient::ChiefLove}, 4 } },
};

class Cook : public Thread
{
    public:
        explicit Cook(size_t id, SafeQueue<Pizza> &commands) : _id(id), _commands(commands) {}
        ~Cook() = default;
        bool cookPizza(PizzaType pizza_name, PizzaIngredients &kitchen_stock);

        void run(bool &is_running, ConditionVariable &stock, Mutex &mutex_stock, PizzaIngredients &kitchen_stock);

    private:
        size_t _id;
        ConditionVariable _wait;
        ConditionVariable _timer;
        Mutex _lock;

        SafeQueue<Pizza> &_commands;
};

};
