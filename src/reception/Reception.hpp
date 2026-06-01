
#pragma once

#include "config/ProgramConfig.hpp"
#include "encapsulation/fork/ProcessManager.hpp"
#include "models/Pizza.hpp"
#include "ipc/socket/Socket.hpp"
#include "cli/ReceptionCLI.hpp"

#include "encapsulation/safe_queue/SafeQueue.hpp"
#include "encapsulation/thread/Thread.hpp"
#include "serialization/Packet.hpp"

#include <sys/types.h>
#include <chrono>
#include <vector>
#include <memory>
#include <atomic>
#include <unordered_set>
#include <string>


namespace plazza {

class Reception
{
    public:
        Reception(ReceptionCLI &cli) : _cli(cli) {}
        ~Reception();

        void AllocateNewOrder(const plazza::Pizza &pizza);
        void ReceptionSetupConfig(const plazza::ProgramConfig &progCfg);
        void ReceptionStatusCheck(void);

        void SpawnKitchenProc(const plazza::ProgramConfig &progCfg);
        void KillKitchenProc(void);
        void ForceShutdownKitchenProc(void);

    private:
        struct KitchenProcess;

        enum class OrderReply {
            None,
            Ack,
            Nack,
        };

        void TryCollectKitchenReplies(int timeoutMs = 0, std::size_t expectedStatusReplies = 0);
        void StopKitchenProcess(KitchenProcess &kitchenProc);
        void ForceStopKitchenProcess(KitchenProcess &kitchenProc);
        void StartKitchenThreads(KitchenProcess &kitchenProc);
        KitchenProcess *SelectKitchenForOrder();
        OrderReply WaitForOrderReply(KitchenProcess &kitchenProc, std::chrono::milliseconds timeout);
        bool HandleCollectedPacket(KitchenProcess &kitchenProc, const Packet &packet, int fd, std::unordered_set<int> &disconnectedFds);
        void RemoveDisconnectedKitchenProcesses(const std::unordered_set<int> &disconnectedFds);

        ReceptionCLI &_cli;

        ProcessManager _processManager;
        std::size_t _kitchenProcTracker = 0;
        plazza::ProgramConfig _progCfg;

        struct KitchenProcess {
            pid_t kitchen_id;
            std::atomic<ssize_t> current_load{0};
            ssize_t max_capacity = 0;
            Socket ipcSocket;

            SafeQueue<plazza::Packet> sendQueue;
            Thread writerThread;
            std::atomic<bool> writerRunning{false};

            SafeQueue<plazza::Packet> recvQueue;
            Thread readerThread;
            std::atomic<bool> readerRunning{false};
            std::string last_status_info;

            // std::unique_ptr<IPCCommunication> IPCChannel;
            [[nodiscard]] bool isOverWorked(void) const {
                return current_load.load() >= max_capacity;
            }
        };

        std::vector<std::unique_ptr<Reception::KitchenProcess>> _kitchenList;
};

}

