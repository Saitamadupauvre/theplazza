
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
#include <vector>
#include <memory>
#include <atomic>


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

    private:
        void TryCollectKitchenReplies(int timeoutMs = 0);

        ReceptionCLI &_cli;

        ProcessManager _processManager;
        std::size_t _kitchenProcTracker = 0;
        plazza::ProgramConfig _progCfg;
        bool _receivedNewOder = false;

        struct KitchensProc {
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

            // std::unique_ptr<IPCCommunication> IPCChannel;
            [[nodiscard]]bool isOverWorked(void) const {
                if (current_load.load() >= max_capacity) { return true; }
                return false;
            }
        };

        std::vector<std::unique_ptr<Reception::KitchensProc>> _kitchenList;
};

}

