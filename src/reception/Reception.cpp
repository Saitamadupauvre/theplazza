
#include "Reception.hpp"
#include "config/ProgramConfig.hpp"
#include "kitchen/Kitchen.hpp"
#include "ipc/poll/PollManager.hpp"
#include "serialization/Packet.hpp"
#include "serialization/PacketIO.hpp"
#include "encapsulation/safe_queue/SafeQueue.hpp"
#include "encapsulation/thread/Thread.hpp"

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

plazza::Reception::~Reception() {}

void plazza::Reception::ReceptionSetupConfig(const plazza::ProgramConfig &progCfg)
{
    _progCfg = progCfg;
}

void plazza::Reception::ReceptionStatusCheck(void)
{
    TryCollectKitchenReplies(200);

    for (auto &kitchenPtr : _kitchenList) {
        kitchenPtr->sendQueue.push(makeTextPacket(MessageType::StatusRequest, ""));
    }
    TryCollectKitchenReplies(200);
    _cli.printMessage("Reception Status Check:");
    _cli.printMessage("Number of active kitchens: " + std::to_string(_kitchenProcTracker));
    for (const auto &kitchenPtr : _kitchenList) {
        std::stringstream ss;
        ss << "Kitchen ID: " << kitchenPtr->kitchen_id
           << ", Current Load: " << kitchenPtr->current_load.load()
           << ", Max Capacity: " << kitchenPtr->max_capacity
           << ", Overworked: " << (kitchenPtr->isOverWorked() ? "Yes" : "No");
        _cli.printMessage(ss.str());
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
    
        auto newKitchenProc = std::make_unique<KitchensProc>();
        newKitchenProc->kitchen_id = kPid;
        newKitchenProc->max_capacity = 2 * progCfg.cooksPerKitchen;
        newKitchenProc->current_load.store(0);
        newKitchenProc->ipcSocket = std::move(parentSocket);

        // start writer thread for this kitchen: it will perform blocking writes
        // so Reception thread is not blocked when enqueueing packets
        newKitchenProc->writerRunning.store(true);
        newKitchenProc->readerRunning.store(true);
        KitchensProc *rawPtr = newKitchenProc.get();
        rawPtr->writerThread.start([rawPtr]() {
            try {
                while (rawPtr->writerRunning.load()) {
                    plazza::Packet pkt = rawPtr->sendQueue.pop();
                    if (!rawPtr->writerRunning.load()) break;
                    try {
                        rawPtr->ipcSocket << pkt;
                    } catch (const std::exception &) {
                        break;
                    }
                }
            } catch (...) {}
        });

        rawPtr->readerThread.start([rawPtr]() {
            try {
                while (rawPtr->readerRunning.load()) {
                    plazza::Packet pkt;
                    try {
                        rawPtr->ipcSocket >> pkt;
                    } catch (const std::exception &) {
                        break;
                    }
                    rawPtr->recvQueue.push(pkt);
                    if (pkt.type == MessageType::Exit)
                        break;
                }
            } catch (...) {}
        });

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

    for (auto &kitchenPtr: _kitchenList) {
        auto &kitchen = *kitchenPtr;
        if (!kitchen.isOverWorked()) {
            if (!targetKitchen || kitchen.current_load.load() < targetKitchen->current_load.load()) {
                targetKitchen = kitchenPtr.get();
            }
        }
    }

    if (targetKitchen == nullptr) {
        SpawnKitchenProc(_progCfg);
        targetKitchen = _kitchenList.back().get();
    }

    for (int attempt = 0; attempt < 3; ++attempt) {
        targetKitchen->sendQueue.push(makePizzaPacket(pizza));

        bool receivedNack = false;
        bool receivedAck = false;

        using clock = std::chrono::steady_clock;
        auto start = clock::now();
        auto timeout = std::chrono::milliseconds(20);
        while (clock::now() - start < timeout) {
            plazza::Packet resp;
            if (targetKitchen->recvQueue.tryPop(resp)) {
                if (resp.type == MessageType::Nack) {
                    receivedNack = true;
                    break;
                } else if (resp.type == MessageType::Ack) {
                    receivedAck = true;
                    break;
                } else if (resp.type == MessageType::Done) {
                    if (targetKitchen->current_load.load() > 0)
                        targetKitchen->current_load.fetch_sub(1);
                }
            } else {
                std::this_thread::sleep_for(std::chrono::milliseconds(2));
            }
        }

        if (receivedNack) {
            if (targetKitchen->current_load.load() > 0)
                targetKitchen->current_load.fetch_sub(1);
            SpawnKitchenProc(_progCfg);
            targetKitchen = _kitchenList.back().get();
            continue;
        }

        if (!receivedAck) {
            targetKitchen->current_load.fetch_add(1);
            break;
        }

        targetKitchen->current_load.fetch_add(1);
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
    // Drain recvQueue for each kitchen. If timeoutMs>0, poll for that duration by looping.
    const int sliceMs = timeoutMs <= 0 ? 0 : std::min(timeoutMs, 50);
    using clock = std::chrono::steady_clock;
    auto start = clock::now();

    auto handle_packet = [&](KitchensProc *k, plazza::Packet &packet, int fd) {
        if (packet.type == MessageType::Exit) {
            disconnectedFds.insert(fd);
            return;
        }
        if ((packet.type == MessageType::Done || packet.type == MessageType::Ack || packet.type == MessageType::Nack) && packet.data.size() >= 4) {
            uint32_t net_id = 0;
            std::memcpy(&net_id, &packet.data[0], sizeof(net_id));
            uint32_t id32 = ntohl(net_id);
            if (packet.type == MessageType::Done && k->current_load.load() > 0) {
                k->current_load.fetch_sub(1);
            }
        }
    };

    if (timeoutMs <= 0) {
        for (auto &kptr : _kitchenList) {
            int fd = kptr->ipcSocket.fd();
            plazza::Packet pkt;
            while (kptr->recvQueue.tryPop(pkt)) {
                handle_packet(kptr.get(), pkt, fd);
            }
        }
    } else {
        int elapsed = 0;
        while (elapsed < timeoutMs) {
            bool any = false;
            for (auto &kptr : _kitchenList) {
                int fd = kptr->ipcSocket.fd();
                plazza::Packet pkt;
                while (kptr->recvQueue.tryPop(pkt)) {
                    handle_packet(kptr.get(), pkt, fd);
                    any = true;
                }
            }
            if (!any) {
                std::this_thread::sleep_for(std::chrono::milliseconds(std::min(sliceMs, timeoutMs - elapsed)));
            }
            elapsed = static_cast<int>(std::chrono::duration_cast<std::chrono::milliseconds>(clock::now() - start).count());
        }
    }

    if (!disconnectedFds.empty()) {
        // stop writer/reader threads for disconnected kitchens and join them
        for (auto &up : _kitchenList) {
            if (disconnectedFds.find(up->ipcSocket.fd()) != disconnectedFds.end()) {
                up->writerRunning.store(false);
                up->readerRunning.store(false);
                try {
                    up->sendQueue.push(makeTextPacket(MessageType::Exit, ""));
                } catch (...) {}
                try {
                    up->recvQueue.push(makeTextPacket(MessageType::Exit, ""));
                } catch (...) {}
                if (up->writerThread.getStatus() == Status::Running) {
                    up->writerThread.wait();
                }
                if (up->readerThread.getStatus() == Status::Running) {
                    up->readerThread.wait();
                }
            }
        }

        _kitchenList.erase(std::remove_if(_kitchenList.begin(), _kitchenList.end(),
            [&](const std::unique_ptr<KitchensProc> &up) {
                return disconnectedFds.find(up->ipcSocket.fd()) != disconnectedFds.end();
            }), _kitchenList.end());
        _kitchenProcTracker = _kitchenList.size();
    }
}
