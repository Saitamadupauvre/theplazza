#include "Kitchen.hpp"

#include "serialization/PacketIO.hpp"

#include <poll.h>
#include <sstream>

namespace plazza
{

namespace {

Pizza parsePizzaPacket(const Packet &packet)
{
    std::string message(packet.data.begin(), packet.data.end());
    std::istringstream iss(message);
    std::string tag;
    Pizza pizza{};
    int type = 0;
    int size = 0;

    if (!(iss >> tag >> pizza.id >> type >> size) || tag != "ORDER")
        throw KitchenException("Invalid order packet");

    pizza.type = static_cast<PizzaType>(type);
    pizza.size = static_cast<PizzaSize>(size);
    return pizza;
}

Packet makeRawPacket(const std::string &msg)
{
    return Packet(std::vector<std::uint8_t>(msg.begin(), msg.end()));
}

} // namespace

Kitchen::Kitchen(unsigned int nb_cooks, unsigned int refill_time_ms, double time_multiplier) : _isOpen(true),
    _nb_cooks(nb_cooks), _refill_time_ms(refill_time_ms), _time_multiplier(time_multiplier), _last_activity(Clock::now()) {

    for (unsigned int i = 0; i < nb_cooks; i++) {
        _cooks.push_back(std::make_unique<Cook>(i, _commands, _time_multiplier));
    }
    for (unsigned int i = 0; i < nb_cooks; i++) {
        _cooks.at(i)->start([this, i]() {
            _cooks.at(i)->run(_isOpen, _stock, _mutex_stock, _ingredients); 
        });
    }
}

Kitchen::~Kitchen()
{
    shutdown();
}

void Kitchen::receivePizza(const Pizza &new_pizza) {
    _commands.push(new_pizza);
    _last_activity = Clock::now();
}

bool Kitchen::tick()
{
    std::unique_lock<std::mutex> lock_stock(_mutex_stock.getOriginMutex());
    bool timeout_refill = _stock.isTimeElapsed(lock_stock, std::chrono::milliseconds(_refill_time_ms));
    if (timeout_refill) {
        _ingredients.refillStocks(_stock);
    }
    if (_commands.empty()) {
        auto now = Clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(now - _last_activity);
        if (elapsed.count() >= 5)
            _isOpen = false;
    }

    return _isOpen;
}

void Kitchen::shutdown()
{
    if (_stopped)
        return;
    _stopped = true;
    _isOpen = false;
    for (unsigned int i = 0; i < _nb_cooks; ++i)
        _commands.push(Pizza{0, PizzaType::Margarita, PizzaSize::S});
    for (auto &cook : _cooks)
        cook->wait();
}

void Kitchen::runKitchen(Socket &socket) {
    while (_isOpen) {
        struct pollfd pfd { socket.fd(), POLLIN, 0 };
        int ret = ::poll(&pfd, 1, 100);
        if (ret < 0)
            throw KitchenException("poll failed in kitchen");

        if (ret > 0 && (pfd.revents & POLLIN)) {
            auto packet = readPacket(socket);
            auto pizza = parsePizzaPacket(packet);
            receivePizza(pizza);
            writePacket(socket, makeRawPacket("ACK " + std::to_string(pizza.id)));
        }

        tick();
    }

    writePacket(socket, makeRawPacket("EXIT"));
    shutdown();
}

};
