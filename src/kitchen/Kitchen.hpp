#pragma once

#include "encapsulation/thread/pool/ThreadPool.hpp"
#include "encapsulation/thread/Thread.hpp"

#include "encapsulation/mutex/Mutex.hpp"
#include "encapsulation/condition_variable/ConditionVariable.hpp"

#include "ingredients/PizzaIngredients.hpp"
#include "cooks/Cook.hpp"

#include "models/Pizza.hpp"

#include <vector>
#include <iostream>

namespace plazza {

class Kitchen
{
    public:
        explicit Kitchen(unsigned int nb_cooks);
        ~Kitchen() = default;

        void receivePizza(const Pizza &new_pizza);

        void cookTask();

    private:
        bool _isOpen;

        std::vector<Cook> _cooks;

        unsigned int _nb_cooks;
        PizzaIngredients _ingredients;

        SafeQueue<Pizza> _commands;

        ConditionVariable _stock;
        Mutex mutex_stock;

        ConditionVariable _open_kitchen;
        Mutex _kitchen_mutex;
};

};
