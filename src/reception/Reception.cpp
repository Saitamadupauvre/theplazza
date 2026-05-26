
#include "Reception.hpp"
#include "config/ProgramConfig.hpp"
#include "kitchen/Kitchen.hpp"
#include "ipc/poll/PollManager.hpp"
#include "serialization/Packet.hpp"
#include "serialization/PacketIO.hpp"

#include <sys/types.h>
#include <unistd.h>
#include <sys/wait.h>
#include <iostream>
#include <sstream>
#include <exception>
#include <arpa/inet.h>
#include <algorithm>
#include <unordered_set>

namespace
{
    using plazza::Packet;
    using plazza::makeTextPacket;
    using plazza::readPacket;
    using plazza::writePacket;
    using plazza::MessageType;

    Packet makePizzaPacket(const plazza::Pizza &pizza)
    {
        std::vector<std::uint8_t> data;
        uint32_t id32 = static_cast<uint32_t>(pizza.id);
        uint32_t net_id = htonl(id32);
        data.resize(6);
        std::memcpy(&data[0], &net_id, sizeof(net_id));
        data[4] = static_cast<std::uint8_t>(static_cast<int>(pizza.type));
        data[5] = static_cast<std::uint8_t>(static_cast<int>(pizza.size));
        return Packet(MessageType::Order, std::move(data));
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
    TryCollectKitchenReplies(200);

    for (auto &kitchen : _kitchenList) {
        writePacket(kitchen.ipcSocket, makeTextPacket(MessageType::StatusRequest, ""));
    }
    TryCollectKitchenReplies(200);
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
            plazza::Kitchen kitchen(
                progCfg.cooksPerKitchen,
                static_cast<unsigned int>(progCfg.refillDelay.toMilliseconds()),
                progCfg.timeMultiplier
            );
            kitchen.runKitchen(childSocket);
        } catch (const std::exception &) {
        }
    };

    auto KitchenExitHandler = [this](int status) {
        if (this->_kitchenProcTracker > 0)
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
        return;
    }
}

void plazza::Reception::KillKitchenProc(void)
{
    TryCollectKitchenReplies(0);
    _processManager.cleanChildren();
}

void plazza::Reception::AllocateNewOrder(const plazza::Pizza &pizza)
{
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

    for (int attempt = 0; attempt < 3; ++attempt) {
        writePacket(targetKitchen->ipcSocket, makePizzaPacket(pizza));

        bool receivedNack = false;
        bool receivedAck = false;
        PollManager pollManager;
        pollManager.addSocket(targetKitchen->ipcSocket.fd(), POLLIN,
            [&](int) {
                auto resp = readPacket(targetKitchen->ipcSocket);
                if (resp.type == MessageType::Nack) {
                    receivedNack = true;
                } else if (resp.type == MessageType::Ack) {
                    receivedAck = true;
                } else if (resp.type == MessageType::Done) {
                    if (targetKitchen->current_load > 0)
                        --targetKitchen->current_load;
                }
            });

        pollManager.pollLoop(200);

        if (receivedNack) {
            if (targetKitchen->current_load > 0)
                --targetKitchen->current_load;
            SpawnKitchenProc(_progCfg);
            targetKitchen = &_kitchenList.back();
            continue;
        }

        targetKitchen->current_load++;
        break;
    }

    TryCollectKitchenReplies(0);
}

void plazza::Reception::TryCollectKitchenReplies(int timeoutMs)
{
    if (_kitchenList.empty())
        return;

    PollManager pm;
    std::unordered_map<int, KitchensProc*> fdmap;
    std::unordered_set<int> disconnectedFds;
    for (auto &kitchen : _kitchenList) {
        int fd = kitchen.ipcSocket.fd();
        fdmap[fd] = &kitchen;
        pm.addSocket(fd, POLLIN, [&](int fd) {
            auto it = fdmap.find(fd);
            if (it == fdmap.end())
                return;
            KitchensProc *k = it->second;
            try {
                auto packet = readPacket(k->ipcSocket);
                if (packet.type == MessageType::Exit) {
                    disconnectedFds.insert(fd);
                    return;
                }
                if ((packet.type == MessageType::Done || packet.type == MessageType::Ack || packet.type == MessageType::Nack) && packet.data.size() >= 4) {
                    uint32_t net_id = 0;
                    std::memcpy(&net_id, &packet.data[0], sizeof(net_id));
                    uint32_t id32 = ntohl(net_id);
                    if (packet.type == MessageType::Done && k->current_load > 0) {
                        --k->current_load;
                    }
                }
            } catch (const std::exception &e) {
                std::string msg = e.what();
                if (msg == "Unexpected end of stream" || msg == "Read failed") {
                    disconnectedFds.insert(fd);
                    return;
                }
            }
        });
    }

    const int sliceMs = timeoutMs <= 0 ? 0 : std::min(timeoutMs, 50);
    if (timeoutMs <= 0) {
        pm.pollLoop(0);
    } else {
        int elapsed = 0;
        while (elapsed < timeoutMs) {
            int step = std::min(sliceMs, timeoutMs - elapsed);
            pm.pollLoop(step);
            elapsed += step;
        }
    }

    if (!disconnectedFds.empty()) {
        _kitchenList.erase(std::remove_if(_kitchenList.begin(), _kitchenList.end(),
            [&](const KitchensProc &k) {
                return disconnectedFds.find(k.ipcSocket.fd()) != disconnectedFds.end();
            }), _kitchenList.end());
        _kitchenProcTracker = _kitchenList.size();
    }
}
