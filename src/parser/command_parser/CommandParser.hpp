#pragma once

#include <string>
#include <functional>
#include <unordered_map>

#include "models/Command.hpp"

namespace plazza
{

class CommandParser
{
public:
    static ParsedCommand parse(const std::string& commandLine);

private:
    static ParsedCommand handleExit(const std::string& args);
    static ParsedCommand handleStatus(const std::string& args);
    static ParsedCommand handlePizzas(const std::string& commandLine);

    static PizzaType stringToType(const std::string& typeStr);
    static PizzaSize stringToSize(const std::string& sizeStr);
    static std::string trim(const std::string& str);

    using CommandHandler = std::function<ParsedCommand(const std::string&)>;
    static const std::unordered_map<std::string, CommandHandler> _commandMap;
};

} // namespace plazza
