#pragma once

#include "models/Pizza.hpp"

namespace plazza
{

enum class CommandType {
    NewOrder,
    StatusRequest,
    Exit,
    Empty,
    Invalid
};

struct ParsedCommand {
    CommandType type;
    std::vector<Pizza> pizzas;
};

} // namespace plazza
