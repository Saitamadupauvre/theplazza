#pragma once

#include <string>
#include <vector>

namespace plazza {

using PizzaID = std::size_t;

enum class PizzaType : int {
    Regina = 1,
    Margarita = 2,
    Americana = 4,
    Fantasia = 8
};

enum class PizzaSize : int {
    S = 1,
    M = 2,
    L = 4,
    XL = 8,
    XXL = 16
};

struct Pizza {
    PizzaID id;
    PizzaType type;
    PizzaSize size;
};

inline std::string toString(PizzaType t) noexcept {
    switch (t) {
        case PizzaType::Regina: return "Regina";
        case PizzaType::Margarita: return "Margarita";
        case PizzaType::Americana: return "Americana";
        case PizzaType::Fantasia: return "Fantasia";
        default: return "Unknown";
    }
}

inline std::string toString(PizzaSize s) noexcept {
    switch (s) {
        case PizzaSize::S: return "S";
        case PizzaSize::M: return "M";
        case PizzaSize::L: return "L";
        case PizzaSize::XL: return "XL";
        case PizzaSize::XXL: return "XXL";
        default: return "Unknown";
    }
}

} // namespace plazza
