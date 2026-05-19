#include "ConfigParser.hpp"

#include "number_parser/NumberParser.hpp"

#include "exceptions/ParsingException.hpp"

#include <limits>

namespace plazza
{

ProgramConfig ConfigParser::parseConfigFile(int argc, const char **argv)
{
    if (argc < 4) {
        throw ParsingException("Not enough arguments provided. Expected 3 arguments: time multiplier, cooks per kitchen, refill delay (ms).");
    }

    double multiplier = NumberParser::parseDouble(argv[1], "time multiplier");
    if (!(multiplier > 0.0))
        throw ParsingException("time multiplier must be > 0");

    long long cooks = NumberParser::parseInteger(argv[2], "cooks per kitchen");
    if (cooks <= 0)
        throw ParsingException("cooks per kitchen must be a positive integer");
    if (static_cast<unsigned long long>(cooks) > std::numeric_limits<std::size_t>::max())
        throw ParsingException("cooks per kitchen is too large");

    long long refillMs = NumberParser::parseInteger(argv[3], "refill delay (ms)");
    if (refillMs < 0)
        throw ParsingException("refill delay (ms) must be non-negative");

    ProgramConfig config;
    config.timeMultiplier = multiplier;
    config.cooksPerKitchen = static_cast<std::size_t>(cooks);
    config.refillDelay = Duration::fromMilliseconds(refillMs);

    return config;
}

} // namespace plazza
