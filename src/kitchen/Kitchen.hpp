#pragma once

#include "encapsulation/thread/Thread.hpp"
#include "encapsulation/thread/pool/ThreadPool.hpp"

#include "encapsulation/mutex/Mutex.hpp"
#include "encapsulation/condition_variable/ConditionVariable.hpp"
#include "ipc/socket/Socket.hpp"

#include "ingredients/PizzaIngredients.hpp"
#include "kitchen/cooks/Cook.hpp"
#include "utils/Time.hpp"

#include "models/Pizza.hpp"

#include <vector>
#include <memory>
#include <iostream>
#include <functional>

namespace plazza {

class Kitchen
{
    public:
        /**
         * @brief Construct a new Kitchen object
         * 
         * @param nb_cooks 
         */
        explicit Kitchen(unsigned int nb_cooks, unsigned int refill_time_ms, double time_multiplier);
        /**
         * @brief Destroy the Kitchen object
         */
        ~Kitchen();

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
        void runKitchen(Socket &socket);

        bool tick();
        void shutdown();
    
    private:
        static constexpr unsigned int _inactivity_delay = 5;

    private:
        bool _isOpen;

        /**
         * @brief Thread pool of cooks
         */
        std::unique_ptr<ThreadPool> _thread_pool;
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
        SafeQueue<Pizza> _completed;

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
        unsigned int _refill_time_ms;
        double _time_multiplier;
        bool _stopped = false;
        TimePoint _last_activity;

        Mutex _socket_mutex;

        /**
         * @brief Kitchen opening condition variable and mutex pair
         * 
         * Check if the kitchen is still running
         */
        ConditionVariable _open_kitchen;
        Mutex _kitchen_mutex;
};

};
