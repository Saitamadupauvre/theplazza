#include "CommandParser.hpp"

#include "models/Pizza.hpp"
#include "exceptions/ParsingException.hpp"
#include "parser/number_parser/NumberParser.hpp"

#include <sstream>
#include <regex>

namespace plazza
{

const std::unordered_map<std::string, CommandParser::CommandHandler> CommandParser::_commandMap = {
    {"exit", &CommandParser::handleExit},
    {"quit", &CommandParser::handleExit},
    {"status", &CommandParser::handleStatus}
};

std::string CommandParser::trim(const std::string& str) {
    const auto strBegin = str.find_first_not_of(" \t");
    if (strBegin == std::string::npos) return "";
    const auto strEnd = str.find_last_not_of(" \t");
    return str.substr(strBegin, strEnd - strBegin + 1);
}

ParsedCommand CommandParser::handleExit(const std::string&) {
    ParsedCommand cmd;
    cmd.type = CommandType::Exit;
    return cmd;
}

ParsedCommand CommandParser::handleStatus(const std::string&) {
    ParsedCommand cmd;
    cmd.type = CommandType::StatusRequest;
    return cmd;
}

ParsedCommand CommandParser::handlePizzas(const std::string& commandLine) {
    ParsedCommand result;
    result.type = CommandType::NewOrder;

    std::stringstream ss(commandLine);
    std::string segment;
    static std::size_t globalPizzaId = 1;
    std::regex pizzaRegex(R"(^([a-zA-Z]+)\s+([A-Z]{1,3})\s+x([0-9]+)$)");

    while (std::getline(ss, segment, ';')) {
        std::string cleanSegment = trim(segment);
        if (cleanSegment.empty()) continue;

        std::smatch matches;
        if (!std::regex_match(cleanSegment, matches, pizzaRegex)) {
            throw ParsingException("Invalid pizza syntax near: '" + cleanSegment + "'");
        }

        PizzaType type = stringToType(matches[1].str());
        PizzaSize size = stringToSize(matches[2].str());
        long long quantity = NumberParser::parseInteger(matches[3].str().c_str(), "Pizza quantity");

        if (quantity <= 0) {
            throw ParsingException("Quantity must be greater than 0 ('" + cleanSegment + "')");
        }

        for (long long i = 0; i < quantity; ++i) {
            Pizza p;
            p.type = type;
            p.size = size;
            p.id = globalPizzaId++;
            result.pizzas.push_back(p);
        }
    }
    return result;
}

ParsedCommand CommandParser::parse(const std::string& commandLine) {
    std::string cleanLine = trim(commandLine);
    if (cleanLine.empty()) {
        return ParsedCommand{CommandType::Empty, {}};
    }

    std::stringstream ss(cleanLine);
    std::string firstWord;
    ss >> firstWord;

    auto it = _commandMap.find(firstWord);
    if (it != _commandMap.end()) {
        std::string arguments;
        std::getline(ss, arguments);
        return it->second(trim(arguments));
    }

    return handlePizzas(cleanLine);
}

PizzaType CommandParser::stringToType(const std::string& typeStr) {
    if (typeStr == "margarita") return PizzaType::Margarita;
    if (typeStr == "regina") return PizzaType::Regina;
    if (typeStr == "americana") return PizzaType::Americana;
    if (typeStr == "fantasia") return PizzaType::Fantasia;
    throw ParsingException("Type de pizza inconnu : '" + typeStr + "'");
}

PizzaSize CommandParser::stringToSize(const std::string& sizeStr) {
    if (sizeStr == "S") return PizzaSize::S;
    if (sizeStr == "M") return PizzaSize::M;
    if (sizeStr == "L") return PizzaSize::L;
    if (sizeStr == "XL") return PizzaSize::XL;
    if (sizeStr == "XXL") return PizzaSize::XXL;
    throw ParsingException("Taille de pizza inconnue : '" + sizeStr + "'");
}

} // namespace plazza
