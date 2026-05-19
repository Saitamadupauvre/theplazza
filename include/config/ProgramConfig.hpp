#pragma once

#include "utils/Time.hpp"

namespace plazza
{

struct ProgramConfig
{
    double timeMultiplier = 1.0;
    std::size_t cooksPerKitchen = 1;
    Duration refillDelay = Duration::fromMilliseconds(5000);
};

} // namespace plazza
