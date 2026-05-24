
#pragma once

#include "../../include/config/ProgramConfig.hpp"
#include "../../include/models/Order.hpp"
#include "../include/encapsulation/fork/ProcessManager.hpp"

#include <sys/types.h>
#include <vector>




class Reception
{
    public:
        Reception();
        ~Reception();

        void AllocateNewOrder(const plazza::Pizza &pizza);
        void ReceptionSetupConfig(const plazza::ProgramConfig &progCfg);
        void ReceptionStatusCheck(void);

        void spawnKitchenProc(const plazza::ProgramConfig &progCfg);
        void killKitchenProc(void);

    private:
        ProcessManager _processManager;
        std::size_t _kitchenProcTracker = 0;
        plazza::ProgramConfig _progCfg;
        bool _receivedNewOder = false;

        struct KitchensProc {
            pid_t kitchen_id;
            ssize_t current_load = 0;
            ssize_t max_capacity = 0;

            // std::unique_ptr<IPCCommunication> IPCChannel;
            [[nodiscard]]bool isOverWorked(void) const {
                if (current_load >= max_capacity) { return true; }
                return false;
            }
        };

        std::vector<Reception::KitchensProc> _kitchenList;
};
