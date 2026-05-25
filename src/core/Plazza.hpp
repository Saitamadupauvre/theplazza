#pragma once

#include "config/ProgramConfig.hpp"
#include "cli/ReceptionCLI.hpp"
#include "models/Command.hpp"
#include "reception/Reception.hpp"

#include <functional>
#include <unordered_map>

namespace plazza
{

class Plazza
{
public:
    Plazza(int argc, const char **argv);
    ~Plazza() = default;

    void run();
    void processUserCommande(const ParsedCommand &cmd);
    int getExitCode() const noexcept { return _exit_code; }

private:
    static constexpr int SUCCESS_STATUS = 0;
    static constexpr int ERROR_STATUS = 84;

private:
    int _exit_code = SUCCESS_STATUS;

    bool _isRunning = false;

    ProgramConfig _config;
    ReceptionCLI _cli;
    Reception _reception;
};

} // namespace plazza
