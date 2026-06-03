#include "ReceptionCLI.hpp"

#include <iostream>
#include <thread>
#include <chrono>
#include <unistd.h>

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
    
    _inputThread.start([this]() {
        runInputListener();
    });
}

void ReceptionCLI::stop()
{
    if (!_isRunning) return;
    _isRunning = false;

    ::close(STDIN_FILENO);

    if (_inputThread.getStatus() == Status::Running) {
        _inputThread.wait();
    }
}

void ReceptionCLI::runInputListener()
{
    std::string line;
    
    while (_isRunning) {
        if (!_canDisplayPrompt) {
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
            continue;
        }
        printPrompt();
        if (!std::getline(std::cin, line)) {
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
