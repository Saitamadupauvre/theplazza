#include "Kitchen.hpp"

#include "serialization/PacketIO.hpp"
#include "ipc/poll/PollManager.hpp"

#include <poll.h>
#include <sstream>
#include <iostream>
#include <arpa/inet.h>
#include <csignal>

namespace plazza
{

namespace {

volatile std::sig_atomic_t g_status_request = 0;

void onStatusRequest([[maybe_unused]] int)
{
    g_status_request = 1;
}

Pizza parsePizzaPacket(const Packet &packet)
{
    if (packet.type != MessageType::Order)
        throw KitchenException("Unexpected packet type for order");

    if (packet.data.size() < 6)
        throw KitchenException("Order payload too small");
    uint32_t net_id = 0;
    std::memcpy(&net_id, &packet.data[0], sizeof(net_id));
    uint32_t id32 = ntohl(net_id);
    Pizza pizza{};
    pizza.id = static_cast<decltype(pizza.id)>(id32);
    pizza.type = static_cast<PizzaType>(packet.data[4]);
    pizza.size = static_cast<PizzaSize>(packet.data[5]);
    return pizza;
}

static void sendIdPacket(Socket &socket, MessageType type, std::size_t id)
{
    uint32_t id32 = static_cast<uint32_t>(id);
    uint32_t net_id = htonl(id32);
    std::vector<std::uint8_t> data(4);
    std::memcpy(&data[0], &net_id, sizeof(net_id));
    socket << Packet(type, std::move(data));
}

static std::string buildKitchenStatus(unsigned int nb_cooks, std::size_t pending_commands,
    const std::string &ingredients)
{
    std::ostringstream oss;
    oss << "Kitchen PID: " << ::getpid()
        << ", Current Load: " << pending_commands
        << "/" << (2 * nb_cooks)
        << ", Ingredients: [" << ingredients << "]";
    return oss.str();
}

} // namespace

Kitchen::Kitchen(unsigned int nb_cooks, unsigned int refill_time_ms, double time_multiplier) : _isOpen(true),
    _thread_pool(std::make_unique<ThreadPool>(nb_cooks)), _nb_cooks(nb_cooks),
    _refill_time_ms(refill_time_ms), _time_multiplier(time_multiplier), _last_activity(Clock::now()) {

    for (unsigned int i = 0; i < nb_cooks; i++) {
        _cooks.push_back(std::make_unique<Cook>(i, _commands, _completed, _time_multiplier));
    }
    for (unsigned int i = 0; i < nb_cooks; i++) {
        _thread_pool->push_task([this, i]() {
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
        if (elapsed.count() >= _inactivity_delay)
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
    if (_thread_pool)
        _thread_pool->shutdown();
}

void Kitchen::runKitchen(Socket &socket) {
    std::signal(SIGUSR1, onStatusRequest);

    PollManager pm;

    pm.addSocket(socket.fd(), POLLIN, [&socket, this](int) {
        plazza::Packet packet;
        socket >> packet;
        if (packet.type == MessageType::Order) {
            auto pizza = parsePizzaPacket(packet);
            size_t capacity = 2 * _nb_cooks;
            if (_commands.size() >= capacity) {
                sendIdPacket(socket, MessageType::Nack, pizza.id);
            } else {
                receivePizza(pizza);
                sendIdPacket(socket, MessageType::Ack, pizza.id);
            }
        } else if (packet.type == MessageType::StatusRequest) {
            std::unique_lock<std::mutex> lock_stock(_mutex_stock.getOriginMutex());
            socket << plazza::makeTextPacket(
                MessageType::StatusReply,
                buildKitchenStatus(_nb_cooks, _commands.size(), _ingredients.toString())
            );
        }
    });

    while (_isOpen) {
        if (g_status_request) {
            g_status_request = 0;
            std::unique_lock<std::mutex> lock_stock(_mutex_stock.getOriginMutex());
            socket << plazza::makeTextPacket(
                MessageType::StatusReply,
                buildKitchenStatus(_nb_cooks, _commands.size(), _ingredients.toString())
            );
        }

        pm.pollLoop(100);

        while (true) {
            Pizza done;
            if (!_completed.tryPop(done))
                break;
            sendIdPacket(socket, MessageType::Done, done.id);
        }

        tick();
    }

    while (true) {
        Pizza done;
        if (!_completed.tryPop(done))
            break;
        sendIdPacket(socket, MessageType::Done, done.id);
    }

    socket << plazza::makeTextPacket(MessageType::Exit, "");
    shutdown();
}

};
