#pragma once

#include "exceptions/ParsingException.hpp"
#include "config/ProgramConfig.hpp"

namespace plazza
{

class ConfigParser
{
public:
    ConfigParser()  = default;
    ~ConfigParser() = default;

    ProgramConfig parseConfigFile(int argc, const char **argv);
};

} // namespace plazza
