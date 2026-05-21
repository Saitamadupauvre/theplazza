#pragma once

#include "models/Pizza.hpp"

namespace plazza {

struct Order {
    Pizza pizza;
    std::size_t count = 1;
};

} // namespace plazza
