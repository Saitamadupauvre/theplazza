#include "ReceptionCLI.hpp"

#include <iostream>

namespace plazza
{

ReceptionCLI::ReceptionCLI() : _isRunning(false) {}

ReceptionCLI::~ReceptionCLI()
{
    stop();
}

void ReceptionCLI::start()
{
    if (_isRunning) return;
    _isRunning = true;
    
    printPrompt();
    
    auto entry = [](void *arg) -> void * {
        static_cast<ReceptionCLI *>(arg)->runInputListener();
        return nullptr;
    };

    _inputThread.start(entry, this);
}

void ReceptionCLI::stop()
{
    if (!_isRunning) return;
    _isRunning = false;

    _wakeableCin.wake();

    if (_inputThread.getStatus() == Status::Running) {
        _inputThread.wait();
    }
}

void ReceptionCLI::runInputListener()
{
    std::string line;
    
    while (_isRunning) {
        if (!_canDisplayPrompt) {
            continue;
        }
        printPrompt();
        if (!_wakeableCin.getline(line)) {
            break;
        }
        if (!line.empty()) {
            _commandQueue.push(line);
        }
        canDisplayPrompt(false);
    }

    if (_isRunning) {
        _commandQueue.push("exit");
    }

    _isRunning = false;
}

std::optional<std::string> ReceptionCLI::popCommand()
{
    std::string cmd;
    
    if (_commandQueue.tryPop(cmd)) {
        return cmd;
    }
    return std::nullopt;
}

void ReceptionCLI::printPrompt()
{
    std::cout << "\rplazza> " << std::flush;
}

void ReceptionCLI::printMessage(const std::string& message)
{
    std::cout << "\r\33[2K" << message << std::endl;
    printPrompt();
}

void ReceptionCLI::printError(const std::string& message)
{
    std::cerr << "\r\33[2K" << message << std::endl;
    printPrompt();
}

} // namespace plazza
