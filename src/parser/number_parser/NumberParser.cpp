#include "NumberParser.hpp"

#include "exceptions/ParsingException.hpp"

#include <cerrno>
#include <cmath>
#include <cstdlib>
#include <string>

namespace plazza
{

double NumberParser::parseDouble(const char *value, const char *name)
{
    if (value == nullptr) {
        throw ParsingException(std::string(name) + " is missing");
    }

    char *end = nullptr;
    errno = 0;
    double parsedValue = std::strtod(value, &end);

    if (end == value || *end != '\0') {
        throw ParsingException(std::string("Invalid ") + name + " (not a valid number): " + value);
    }
    if (errno == ERANGE || !std::isfinite(parsedValue)) {
        throw ParsingException(std::string("Invalid ") + name + " (out of range): " + value);
    }

    return parsedValue;
}

long long NumberParser::parseInteger(const char *value, const char *name)
{
    if (value == nullptr) {
        throw ParsingException(std::string(name) + " is missing");
    }

    char *end = nullptr;
    errno = 0;
    long long parsedValue = std::strtoll(value, &end, 10);

    if (end == value || *end != '\0') {
        throw ParsingException(std::string("Invalid ") + name + " (not an integer): " + value);
    }
    if (errno == ERANGE) {
        throw ParsingException(std::string("Invalid ") + name + " (out of range): " + value);
    }

    return parsedValue;
}

} // namespace plazza