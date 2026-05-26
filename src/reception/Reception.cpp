
#include "Reception.hpp"
#include "config/ProgramConfig.hpp"
#include "kitchen/Kitchen.hpp"
#include "serialization/Packet.hpp"
#include "serialization/PacketIO.hpp"

#include <sys/types.h>
#include <unistd.h>
#include <sys/wait.h>
#include <poll.h>
#include <iostream>
#include <sstream>
#include <exception>

namespace
{
    using plazza::Packet;
    using plazza::makeTextPacket;
    using plazza::readPacket;
    using plazza::writePacket;

    Packet makePizzaPacket(const plazza::Pizza &pizza)
    {
        std::ostringstream oss;
        oss << "ORDER " << pizza.id << ' '
            << static_cast<int>(pizza.type) << ' '
            << static_cast<int>(pizza.size);
        return makeTextPacket(oss.str());
    }

}



plazza::Reception::Reception()
{
    _kitchenProcTracker = 0;
}

plazza::Reception::~Reception() {}

void plazza::Reception::ReceptionSetupConfig(const plazza::ProgramConfig &progCfg)
{
    _progCfg = progCfg;
}

void plazza::Reception::ReceptionStatusCheck(void)
{
    TryCollectKitchenReplies();
    std::cout << "Reception Status Check:" << std::endl;
    std::cout << "Number of active kitchens: " << _kitchenProcTracker << std::endl;
    for (const auto &kitchen : _kitchenList) {
        std::cout << "Kitchen ID: " << kitchen.kitchen_id
                  << ", Current Load: " << kitchen.current_load
                  << ", Max Capacity: " << kitchen.max_capacity
                  << ", Overworked: " << (kitchen.isOverWorked() ? "Yes" : "No") << std::endl;
    }
}

void plazza::Reception::SpawnKitchenProc(const plazza::ProgramConfig &progCfg)
{
    auto sockets = Socket::createPair();
    Socket parentSocket = std::move(sockets.first);
    Socket childSocket = std::move(sockets.second);

    auto KitchenTask = [childSocket = std::move(childSocket), progCfg]() mutable {
        try {
            std::cout << "Kitchen process started with PID: " << getpid() << std::endl;
            plazza::Kitchen kitchen(
                progCfg.cooksPerKitchen,
                static_cast<unsigned int>(progCfg.refillDelay.toMilliseconds()),
                progCfg.timeMultiplier
            );
            kitchen.runKitchen(childSocket);
        } catch (const std::exception &e) {
            std::cerr << "Kitchen process error: " << e.what() << std::endl;
        }
    };

    auto KitchenExitHandler = [this](int status) {
        std::cout << "Kitchen process with PID " << getpid() << " exited with status " << status << std::endl;
        this->_kitchenProcTracker--;
    };

    try {
        pid_t kPid = _processManager.forkChild(KitchenTask, KitchenExitHandler);
    
        KitchensProc newKitchenProc;
        newKitchenProc.kitchen_id = kPid;
        newKitchenProc.max_capacity = 2 * progCfg.cooksPerKitchen;
        newKitchenProc.current_load = 0;
        newKitchenProc.ipcSocket = std::move(parentSocket);

        _kitchenList.push_back(std::move(newKitchenProc));
        _kitchenProcTracker++;
    } catch (const ProcessManager::ProcessManagerException &e) {
        std::cerr << "Failed to spawn kitchen process: " << e.what() << std::endl;
        return;
    }
}

void plazza::Reception::KillKitchenProc(void)
{
    TryCollectKitchenReplies();
    _processManager.cleanChildren();
}

void plazza::Reception::AllocateNewOrder(const plazza::Pizza &pizza)
{
    std::cout << "Allocating new order: Pizza ID " << pizza.id
              << ", Type: " << static_cast<int>(pizza.type)
              << ", Size: " << static_cast<int>(pizza.size) << std::endl;
    KitchensProc *targetKitchen = nullptr;

    for (auto &kitchen: _kitchenList) {
        if (!kitchen.isOverWorked()) {
            if (!targetKitchen || kitchen.current_load < targetKitchen->current_load) {
                targetKitchen = &kitchen;
            }
        }
    }

    if (targetKitchen == nullptr) {
        SpawnKitchenProc(_progCfg);
        targetKitchen = &_kitchenList.back();
    }

    writePacket(targetKitchen->ipcSocket, makePizzaPacket(pizza));

    targetKitchen->current_load++;
    TryCollectKitchenReplies();

    for (const auto &kitchen : _kitchenList) {
        std::cout << "Kitchen ID: " << kitchen.kitchen_id
                  << ", Current Load: " << kitchen.current_load
                  << ", Max Capacity: " << kitchen.max_capacity
                  << ", Overworked: " << (kitchen.isOverWorked() ? "Yes" : "No") << std::endl;
    }
}

void plazza::Reception::TryCollectKitchenReplies(void)
{
    for (auto &kitchen : _kitchenList) {
        struct pollfd pfd { kitchen.ipcSocket.fd(), POLLIN, 0 };
        if (::poll(&pfd, 1, 0) <= 0 || !(pfd.revents & POLLIN))
            continue;

        auto packet = readPacket(kitchen.ipcSocket);
        std::string message(packet.data.begin(), packet.data.end());
        if (message.rfind("ACK ", 0) == 0 && kitchen.current_load > 0)
            --kitchen.current_load;
        std::cout << "[reception] " << message << std::endl;
    }
}
