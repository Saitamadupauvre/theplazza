#pragma once

#include <string>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <thread>
#include <atomic>
#include <optional>

#include "encapsulation/SafeQueue.hpp"
#include "WakeableCin.hpp"

namespace plazza
{

class ReceptionCLI
{
public:
    ReceptionCLI();
    ~ReceptionCLI();

    void start();
    void stop();

    std::optional<std::string> popCommand();

    void printMessage(const std::string& message);
    void printError(const std::string& message);
    void printPrompt();

    void canDisplayPrompt(bool canDisplay = true) { _canDisplayPrompt = canDisplay; }

private:
    void runInputListener();

    std::thread _inputThread;
    std::atomic<bool> _isRunning;
    std::atomic<bool> _canDisplayPrompt;

    SafeQueue<std::string> _commandQueue;
    WakeableCin _wakeableCin;
};

} // namespace plazza
