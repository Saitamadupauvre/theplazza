#pragma once

#include "config/ProgramConfig.hpp"

namespace plazza
{

class Plazza
{
public:
    Plazza(int argc, const char **argv);
    ~Plazza() = default;

    void run();
    int getExitCode() const noexcept { return _exit_code; }

private:
    static constexpr int SUCCESS_STATUS = 0;
    static constexpr int ERROR_STATUS = 84;

private:
    int _exit_code = SUCCESS_STATUS;

    ProgramConfig _config;
};

} // namespace plazza
