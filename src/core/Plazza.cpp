#include "Plazza.hpp"

#include <iostream>

#include "parser/config_parser/ConfigParser.hpp"

namespace plazza
{

Plazza::Plazza(int argc, const char **argv)
{
    ConfigParser parser;

    try {
        _config = parser.parseConfigFile(argc, argv);
    } catch (const ParsingException &e) {
        std::cerr << "Error parsing config file: " << e.what() << std::endl;
        _exit_code = ERROR_STATUS;
        return;
    }
}

void Plazza::run()
{
    if (_exit_code != SUCCESS_STATUS)
        return;
    
    std::cout << "Plazza is running with the following configuration:" << std::endl;
    std::cout << "Time Multiplier: " << _config.timeMultiplier << std::endl;
    std::cout << "Cooks per Kitchen: " << _config.cooksPerKitchen << std::endl;
    std::cout << "Refill Delay: " << _config.refillDelay.toMilliseconds() << " ms" << std::endl;
}

} // namespace plazza
