#pragma once

#include <string>
#include <optional>
#include <atomic>

#include "encapsulation/safe_queue/SafeQueue.hpp"
#include "encapsulation/thread/Thread.hpp"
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

    Thread _inputThread;
    std::atomic<bool> _isRunning;
    std::atomic<bool> _canDisplayPrompt;

    SafeQueue<std::string> _commandQueue;
    WakeableCin _wakeableCin;
};

} // namespace plazza
