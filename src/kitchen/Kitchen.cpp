#include "Kitchen.hpp"

namespace plazza
{

Kitchen::Kitchen(unsigned int nb_cooks) : _isOpen(true), _nb_cooks(nb_cooks) {
    for (unsigned int i = 0; i < nb_cooks; i++) {
        _cooks.emplace_back(Cook(i, _commands));
    }
    for (unsigned int i = 0; i < nb_cooks; i++) {
        _cooks.at(i).start(&Cook::run, &_cooks.at(i));
    }
}

void Kitchen::receivePizza(const Pizza &new_pizza) {
    _commands.push(new_pizza);
}

void Kitchen::cookTask() {
    while (_isOpen) {
        std::unique_lock<std::mutex> lock_thread(_kitchen_mutex.getOriginMutex());
        while (_commands.empty() && _isOpen) {
            if (_open_kitchen.isTimeElapsed(lock_thread, std::chrono::seconds(5))) {
                _isOpen = false;
                break;
            }
        }
    }
}

};
