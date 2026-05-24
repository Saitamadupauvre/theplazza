
#include "./Reception.hpp"
#include "../include/config/ProgramConfig.hpp"
#include "../../include/models/Command.hpp"

#include <sys/types.h>
#include <unistd.h>
#include <sys/wait.h>
#include <iostream>



Reception::Reception()
{
    _kitchenProcTracker = 0;
}

Reception::~Reception() {}

void Reception::ReceptionSetupConfig(const plazza::ProgramConfig &progCfg)
{
    _progCfg = progCfg;
}

void Reception::ReceptionStatusCheck(void)
{
    std::cout << "Reception Status Check:" << std::endl;
    std::cout << "Number of active kitchens: " << _kitchenProcTracker << std::endl;
    for (const auto &kitchen : _kitchenList) {
        std::cout << "Kitchen ID: " << kitchen.kitchen_id
                  << ", Current Load: " << kitchen.current_load
                  << ", Max Capacity: " << kitchen.max_capacity
                  << ", Overworked: " << (kitchen.isOverWorked() ? "Yes" : "No") << std::endl;
    }
}

void Reception::spawnKitchenProc(const plazza::ProgramConfig &progCfg)
{
    auto KitchenTask = [this, progCfg]() {
        //Kitchen stuff with threads etc.
        std::cout << "Kitchen process started with PID: " << getpid() << " alive for 20 secs" << std::endl;
        sleep(20);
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
        // newKitchenProc.IPCChannel = std::move(newIpcChannel);

        _kitchenList.push_back(newKitchenProc);
        _kitchenProcTracker++;
    } catch (const ProcessManager::ProcessManagerException &e) {
        std::cerr << "Failed to spawn kitchen process: " << e.what() << std::endl;
        return;
    }
}

void Reception::killKitchenProc(void)
{
    _processManager.cleanChildren();
}

void Reception::AllocateNewOrder(const plazza::Pizza &pizza)
{
    std::cout << "Allocating new order: Pizza ID " << pizza.id
              << ", Type: " << static_cast<int>(pizza.type)
              << ", Size: " << static_cast<int>(pizza.size) << std::endl;
    KitchensProc *targetKitchen = nullptr;

    for (auto &kitchen: _kitchenList) {
        if (!kitchen.isOverWorked()) {
            if (!targetKitchen || kitchen.current_load < targetKitchen->current_load) {
                targetKitchen = &kitchen;
                break;
            }
        }
    }

    if (targetKitchen == nullptr) {
        spawnKitchenProc(_progCfg);
        targetKitchen = &_kitchenList.back();
    }

    // targetKitchen->IPCChannel->sendOrder(order);

    targetKitchen->current_load++;

    for (const auto &kitchen : _kitchenList) {
        std::cout << "Kitchen ID: " << kitchen.kitchen_id
                  << ", Current Load: " << kitchen.current_load
                  << ", Max Capacity: " << kitchen.max_capacity
                  << ", Overworked: " << (kitchen.isOverWorked() ? "Yes" : "No") << std::endl;
    }
}
