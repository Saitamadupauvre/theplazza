#pragma once

#include "encapsulation/thread/Thread.hpp"

#include "encapsulation/mutex/Mutex.hpp"
#include "encapsulation/condition_variable/ConditionVariable.hpp"

#include "ingredients/PizzaIngredients.hpp"
#include "cooks/Cook.hpp"

#include "models/Pizza.hpp"

#include <vector>
#include <memory>
#include <iostream>

namespace plazza {

class Kitchen
{
    public:
        /**
         * @brief Construct a new Kitchen object
         * 
         * @param nb_cooks 
         */
        explicit Kitchen(unsigned int nb_cooks, unsigned int refill_time);
        /**
         * @brief Destroy the Kitchen object
         */
        ~Kitchen() = default;

        /**
         * @brief Receive a new pizza to prepare via the communication process
         * 
         * @param new_pizza 
         */
        void receivePizza(const Pizza &new_pizza);

        /**
         * @brief Run the kitchen process
         * 
         * Check if the kitchen should exit or not while cooks are working
         */
        void runKitchen();

    private:
        bool _isOpen;

        /**
         * @brief Thread pool of cooks
         */
        std::vector<std::unique_ptr<Cook>> _cooks;
        unsigned int _nb_cooks;

        /**
         * @brief Available ingredients for recipes
         */
        PizzaIngredients _ingredients;

        /**
         * @brief Commands safe queue to be prepared by cooks
         */
        SafeQueue<Pizza> _commands;

        /**
         * @brief Stock condition variable and mutex pair
         * 
         * Block workers if there is not enough stock
         */
        ConditionVariable _stock;
        Mutex _mutex_stock;

        /**
         * @brief Number of seconds between each ingredients refill
         */
        unsigned int _refill_time;

        /**
         * @brief Kitchen opening condition variable and mutex pair
         * 
         * Check if the kitchen is still running
         */
        ConditionVariable _open_kitchen;
        Mutex _kitchen_mutex;
};

};
