#pragma once

#include <unordered_map>
#include <string>
#include <vector>
#include <chrono>

#include "encapsulation/thread/Thread.hpp"
#include "encapsulation/mutex/Mutex.hpp"
#include "kitchen/ingredients/PizzaIngredients.hpp"
#include "exceptions/KitchenException.hpp"
#include "encapsulation/mutex/scoped_lock/ScopedLock.hpp"
#include "encapsulation/safe_queue/SafeQueue.hpp"

#include "encapsulation/condition_variable/ConditionVariable.hpp"
#include "utils/Time.hpp"

#include "models/Pizza.hpp"

namespace plazza  {

/**
 * @brief Struct to regroup elements composing a pizza with the cooking time
 */
struct PizzaRecipe {
    std::vector<Ingredient> ingredients;
    size_t cooking_time;
};

/**
 * @brief Map of available pizzas
 */
const inline std::unordered_map<PizzaType, PizzaRecipe> Pizzas {
    { PizzaType::Margarita, { {Ingredient::Dough, Ingredient::Tomato, Ingredient::Gruyere}, 1 } },
    { PizzaType::Regina,    { {Ingredient::Dough, Ingredient::Tomato, Ingredient::Gruyere, Ingredient::Ham, Ingredient::Mushrooms}, 2 } },
    { PizzaType::Americana, { {Ingredient::Dough, Ingredient::Tomato, Ingredient::Gruyere, Ingredient::Steak}, 2 } },
    { PizzaType::Fantasia,  { {Ingredient::Dough, Ingredient::Tomato, Ingredient::Eggplant, Ingredient::GoatCheese, Ingredient::ChiefLove}, 4 } },
};

enum class CookStatus {
    IDLE,
    COOKING
};

class Cook : public Thread
{
    public:
        /**
         * @brief Construct a new Cook object
         * @param id 
         * @param commands 
         */
        explicit Cook(size_t id, SafeQueue<Pizza> &commands, SafeQueue<Pizza> &completed, double time_multiplier)
            : _id(id), _commands(commands), _completed(completed), _time_multiplier(time_multiplier), _status(CookStatus::IDLE) {}
        ~Cook() = default;

        /**
         * @brief Cook pizza method
         * 
         * Prepare a command and consume the kitchen stock
         * @param pizza_name 
         * @param kitchen_stock 
         * @return true 
         * @return false 
         */
        bool cookPizza(Pizza &pizza_to_cook, PizzaIngredients &kitchen_stock, Mutex &stock_mutex);

        /**
         * @brief Consume ingredient from the kitchen stock method
         * 
         * @param recipe 
         * @param kitchen_stock 
         * @param mutex 
         * @return true 
         * @return false 
         */
        bool consumeIngredients(const PizzaRecipe &recipe, PizzaIngredients &kitchen_stock, Mutex &mutex);

        /**
         * @brief Principal loop for Cook
         * 
         * Cook pizzas from the commands queue and wait if there is not enough ingredients
         * @param is_running 
         * @param stock 
         * @param mutex_stock 
         * @param kitchen_stock 
         */
        void run(bool &is_running, ConditionVariable &stock, Mutex &mutex_stock, PizzaIngredients &kitchen_stock);

        /**
         * @brief Get the Cook status
         * 
         * @return const std::string 
         */
        const std::string getStatusString();

        /**
         * @brief Convert type and size of pizza to string
         * 
         * @param type 
         * @return const std::string 
         */
        const std::string pizzaTypeToString(PizzaType &type);

        const std::string pizzaSizeToString(PizzaSize &size);

    private:
        size_t _id;
        SafeQueue<Pizza> &_commands;
        SafeQueue<Pizza> &_completed;
        double _time_multiplier;
        CookStatus _status;

        Pizza _current_pizza{};
        Mutex _cook_mutex;
};

};
