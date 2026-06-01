#include "Reception.hpp"
#include "config/ProgramConfig.hpp"
#include "kitchen/Kitchen.hpp"
#include "serialization/Packet.hpp"
#include "serialization/PacketIO.hpp"
#include "encapsulation/safe_queue/SafeQueue.hpp"
#include "encapsulation/thread/Thread.hpp"

#include <sstream>
#include <exception>
#include <algorithm>
#include <unordered_set>
#include <csignal>
#include <sys/poll.h>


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
    TryCollectKitchenReplies(10);

    for (auto &kitchenPtr : _kitchenList) {
        kitchenPtr->last_status_info.clear();
        kitchenPtr->sendQueue.push(makeTextPacket(MessageType::StatusRequest, ""));
    }

    TryCollectKitchenReplies(800, _kitchenList.size());

    _cli.printMessage("\n==== RECEPTION STATUS ====");
    _cli.printMessage("Active Kitchens Processes: " + std::to_string(_kitchenProcTracker));
    _cli.printMessage("----------------------------");

    for (const auto &kitchenPtr : _kitchenList) {
        if (kitchenPtr->last_status_info.empty()) {
            _cli.printMessage("[Kitchen : " + std::to_string(kitchenPtr->kitchen_id) + " is waiting for data");
            continue;
        }

        std::string raw = kitchenPtr->last_status_info;
        std::stringstream ss(raw);
        std::string partPID, partLoad, partCooks, partIngredients;
        std::getline(ss, partPID, ';');
        std::getline(ss, partLoad, ';');
        std::getline(ss, partCooks, ';');
        std::getline(ss, partIngredients, ';');

        if (partCooks.find('[') != std::string::npos) {
            partCooks = partCooks.substr(partCooks.find('[') + 1);
            if (!partCooks.empty() && partCooks.back() == ']') partCooks.pop_back();
        }
        if (partIngredients.find('[') != std::string::npos) {
            partIngredients = partIngredients.substr(partIngredients.find('[') + 1);
            if (!partIngredients.empty() && partIngredients.back() == ']') partIngredients.pop_back();
        }

        _cli.printMessage("[Kitchen #" + partPID.substr(partPID.find(':') + 1) + "]");
        _cli.printMessage("• Total capacity occupancy: " + partLoad.substr(partLoad.find(':') + 1));
        _cli.printMessage("• Cooks Status:");
        
        std::stringstream cooksSS(partCooks);
        std::string singleCook;
        int cookId = 1;
        while (std::getline(cooksSS, singleCook, ',')) {
            if (singleCook.empty()) continue;
            std::replace(singleCook.begin(), singleCook.end(), ':', ' ');
            _cli.printMessage("  -> Cook #" + std::to_string(cookId++) + ": " + singleCook);
        }
        _cli.printMessage("• Ingredients Stock: " + partIngredients);
        _cli.printMessage("----------------------------\n");
    }
    _cli.printMessage("==============================\n");
}

bool plazza::Reception::HandleCollectedPacket(KitchenProcess &kitchenProc, const Packet &packet, int fd, std::unordered_set<int> &disconnectedFds)
{
    if (packet.type == MessageType::Exit) {
        disconnectedFds.insert(fd);
        return false;
    }

    if (packet.type == MessageType::StatusReply) {
        std::string info(packet.data.begin(), packet.data.end());
        kitchenProc.last_status_info = info; 
        return true;
    }

    if (packet.type == MessageType::Done && kitchenProc.current_load.load() > 0) {
        kitchenProc.current_load.fetch_sub(1);
    }

    return false;
}


void plazza::Reception::StartKitchenThreads(Reception::KitchenProcess &kitchenProc)
{
    kitchenProc.writerRunning.store(true);
    kitchenProc.readerRunning.store(true);

    auto *rawPtr = &kitchenProc;

    rawPtr->writerThread.start([rawPtr]() {
        while (rawPtr->writerRunning.load()) {
            Packet pkt = rawPtr->sendQueue.pop();
            if (!rawPtr->writerRunning.load())
                break;
            try {
                rawPtr->ipcSocket << pkt;
            } catch (const std::exception &) {
                break;
            }
        }
    });

    rawPtr->readerThread.start([rawPtr]() {
        struct pollfd pfd{};
        pfd.fd = rawPtr->ipcSocket.fd();
        pfd.events = POLLIN;

        while (rawPtr->readerRunning.load()) {
            int ret = ::poll(&pfd, 1, 10);
            
            if (ret < 0) break;
            if (ret == 0) continue;
            if (pfd.revents & (POLLIN | POLLHUP | POLLERR)) {
                Packet pkt;
                try {
                    rawPtr->ipcSocket >> pkt;
                } catch (const std::exception &) {
                    break;
                }
                rawPtr->recvQueue.push(pkt);
                if (pkt.type == MessageType::Exit)
                    break;
            }
        }
    });
}
void plazza::Reception::StopKitchenProcess(Reception::KitchenProcess &kitchenProc)
{
    kitchenProc.writerRunning.store(false);
    kitchenProc.readerRunning.store(false);

    kitchenProc.sendQueue.push(makeTextPacket(MessageType::Exit, ""));
    kitchenProc.recvQueue.push(makeTextPacket(MessageType::Exit, ""));

    if (kitchenProc.writerThread.getStatus() == Status::Running) {
        kitchenProc.writerThread.wait();
    }
    if (kitchenProc.readerThread.getStatus() == Status::Running) {
        kitchenProc.readerThread.wait();
    }
}

void plazza::Reception::ForceStopKitchenProcess(Reception::KitchenProcess &kitchenProc)
{
    kitchenProc.writerRunning.store(false);
    kitchenProc.readerRunning.store(false);

    try {
        kitchenProc.ipcSocket.shutdown();
    } catch (const Socket::SocketException &) {
    }

    if (kitchenProc.sendQueue.empty()) {
        kitchenProc.sendQueue.push(makeTextPacket(MessageType::Exit, ""));
    }
    kitchenProc.recvQueue.push(makeTextPacket(MessageType::Exit, ""));

    if (kitchenProc.writerThread.getStatus() == Status::Running) {
        kitchenProc.writerThread.wait();
    }
    if (kitchenProc.readerThread.getStatus() == Status::Running) {
        kitchenProc.readerThread.wait();
    }
}

void plazza::Reception::RemoveDisconnectedKitchenProcesses(const std::unordered_set<int> &disconnectedFds)
{
    if (disconnectedFds.empty()) {
        return;
    }

    for (auto &up : _kitchenList) {
        if (disconnectedFds.find(up->ipcSocket.fd()) != disconnectedFds.end()) {
            StopKitchenProcess(*up);
        }
    }

    _kitchenList.erase(std::remove_if(_kitchenList.begin(), _kitchenList.end(),
        [&](const std::unique_ptr<KitchenProcess> &up) {
            return disconnectedFds.find(up->ipcSocket.fd()) != disconnectedFds.end();
        }), _kitchenList.end());
    _kitchenProcTracker = _kitchenList.size();
}

plazza::Reception::OrderReply plazza::Reception::WaitForOrderReply(KitchenProcess &kitchenProc, std::chrono::milliseconds timeout)
{
    using clock = std::chrono::steady_clock;
    const auto start = clock::now();

    while (clock::now() - start < timeout) {
        Packet resp;
        
        if (kitchenProc.recvQueue.tryPop(resp)) {
            if (resp.type == MessageType::Ack) return OrderReply::Ack;
            if (resp.type == MessageType::Nack) return OrderReply::Nack;
            if (resp.type == MessageType::Done && kitchenProc.current_load.load() > 0) {
                kitchenProc.current_load.fetch_sub(1);
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    return OrderReply::None;
}

plazza::Reception::KitchenProcess *plazza::Reception::SelectKitchenForOrder()
{
    KitchenProcess *targetKitchen = nullptr;

    for (auto &kitchenPtr : _kitchenList) {
        auto &kitchen = *kitchenPtr;
        if (kitchen.isOverWorked())
            continue;

        if (!targetKitchen || kitchen.current_load.load() < targetKitchen->current_load.load()) {
            targetKitchen = kitchenPtr.get();
        }
    }

    return targetKitchen;
}

void plazza::Reception::SpawnKitchenProc(const plazza::ProgramConfig &progCfg)
{
    auto sockets = Socket::createPair();
    Socket parentSocket = std::move(sockets.first);
    Socket childSocket = std::move(sockets.second);

    auto KitchenTask = [childSocket = std::move(childSocket), progCfg]() mutable {
        plazza::Kitchen kitchen(
            progCfg.cooksPerKitchen,
            static_cast<unsigned int>(progCfg.refillDelay.toMilliseconds()),
            progCfg.timeMultiplier
        );
        kitchen.runKitchen(childSocket);
    };

    auto KitchenExitHandler = [this]([[maybe_unused]] int status) {
        if (this->_kitchenProcTracker > 0)
            this->_kitchenProcTracker--;
    };

    try {
        pid_t kPid = _processManager.forkChild(KitchenTask, KitchenExitHandler);
    
        auto newKitchenProc = std::make_unique<KitchenProcess>();
        newKitchenProc->kitchen_id = kPid;
        newKitchenProc->max_capacity = 2 * progCfg.cooksPerKitchen;
        newKitchenProc->current_load.store(0);
        newKitchenProc->ipcSocket = std::move(parentSocket);

        StartKitchenThreads(*newKitchenProc);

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

void plazza::Reception::ForceShutdownKitchenProc(void)
{
    _processManager.killChildren();

    for (auto &kitchenPtr : _kitchenList) {
        ForceStopKitchenProcess(*kitchenPtr);
    }

    _kitchenList.clear();
    _kitchenProcTracker = 0;
}

void plazza::Reception::AllocateNewOrder(const plazza::Pizza &pizza)
{
    KitchenProcess *targetKitchen = SelectKitchenForOrder();

    if (targetKitchen == nullptr) {
        SpawnKitchenProc(_progCfg);
        targetKitchen = _kitchenList.back().get();
    }

    for (int attempt = 0; attempt < 3; ++attempt) {
        targetKitchen->sendQueue.push(makePizzaPacket(pizza));

        const auto reply = WaitForOrderReply(*targetKitchen, std::chrono::milliseconds(20));

        if (reply == OrderReply::Nack) {
            if (targetKitchen->current_load.load() > 0)
                targetKitchen->current_load.fetch_sub(1);
            SpawnKitchenProc(_progCfg);
            targetKitchen = _kitchenList.back().get();
            continue;
        }

        targetKitchen->current_load.fetch_add(1);
        break;
    }

    TryCollectKitchenReplies(0);
}

void plazza::Reception::TryCollectKitchenReplies(int timeoutMs, std::size_t expectedStatusReplies)
{
    if (_kitchenList.empty())
        return;

    std::unordered_set<int> disconnectedFds;
    using clock = std::chrono::steady_clock;
    auto start = clock::now();
    std::size_t collectedStatusReplies = 0;

    while (true) {
        for (auto &kptr : _kitchenList) {
            int fd = kptr->ipcSocket.fd();
            
            Packet pkt;
            while (kptr->recvQueue.tryPop(pkt)) {
                if (HandleCollectedPacket(*kptr, pkt, fd, disconnectedFds)) {
                    ++collectedStatusReplies;
                }
            }
        }
        if (expectedStatusReplies > 0 && collectedStatusReplies >= expectedStatusReplies) {
            break;
        }
        auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(clock::now() - start).count();
        if (elapsed >= timeoutMs) {
            break;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    RemoveDisconnectedKitchenProcesses(disconnectedFds);
}
