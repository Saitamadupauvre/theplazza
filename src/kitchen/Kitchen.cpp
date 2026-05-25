#include "Kitchen.hpp"

namespace plazza
{

Kitchen::Kitchen(unsigned int nb_cooks, unsigned int refill_time) : _isOpen(true),
    _nb_cooks(nb_cooks), _refill_time(refill_time) {

    for (unsigned int i = 0; i < nb_cooks; i++) {
        _cooks.push_back(std::make_unique<Cook>(i, _commands));
    }
    for (unsigned int i = 0; i < nb_cooks; i++) {
        _cooks.at(i)->start([this, i]() {
            _cooks.at(i)->run(_isOpen, _stock, _mutex_stock, _ingredients); 
        });
    }
}

void Kitchen::receivePizza(const Pizza &new_pizza) {
    _commands.push(new_pizza);
}

void Kitchen::runKitchen() {
    auto inactivity_start = std::chrono::steady_clock::now();

    while (_isOpen) {
        std::unique_lock<std::mutex> lock_stock(_mutex_stock.getOriginMutex());
        bool timeout_refill = _stock.isTimeElapsed(lock_stock, std::chrono::seconds(_refill_time));
        if (timeout_refill) {
            _ingredients.refillStocks(_stock); 
        }
        if (!_commands.empty()) {
            inactivity_start = std::chrono::steady_clock::now();
        } else {
            auto now = std::chrono::steady_clock::now();
            auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(now - inactivity_start);

            if (elapsed.count() >= 5) {
                _isOpen = false;
            }
        }
    }
}

};
