#include "Plazza.hpp"

#include <iostream>

#include "parser/config_parser/ConfigParser.hpp"
#include "parser/command_parser/CommandParser.hpp"
#include "models/Command.hpp"
#include <unordered_map>
#include <functional>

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
    
    _isRunning = true;
    
    _cli.start();
    _reception.ReceptionSetupConfig(_config);

    while (_isRunning) {
        _cli.canDisplayPrompt();
        _reception.killKitchenProc();

        auto command = _cli.popCommand();
        if (command) {
            try {
                ParsedCommand parsed = CommandParser::parse(*command);
                processUserCommande(parsed);
            } catch (const ParsingException &e) {
                _cli.printError(e.what());
            }
        }
    }

    _cli.stop();
}

void Plazza::processUserCommande(const ParsedCommand &cmd)
{
    using Handler = std::function<void(const ParsedCommand&)>;
    const std::unordered_map<CommandType, Handler> handlers{
        { CommandType::Exit, [this](const ParsedCommand &) { _isRunning = false; } },
        { CommandType::Empty, []([[maybe_unused]] const ParsedCommand &) {} },
        { CommandType::StatusRequest, [this](const ParsedCommand &) {
                _cli.printMessage("Status requested.");
                _reception.ReceptionStatusCheck();
            }
        },
        { CommandType::NewOrder, [this](const ParsedCommand &p) {
                for (const auto &pizza : p.pizzas) {
                    _reception.AllocateNewOrder(pizza);
                    (void)pizza; // placeholder: integrate order handling here
                }
                _cli.printMessage("New order received: " + std::to_string(p.pizzas.size()) + " pizzas.");
            }
        },
        { CommandType::Invalid, [this](const ParsedCommand &) {
                _cli.printError("Invalid command.");
            }
        }
    };

    auto it = handlers.find(cmd.type);
    if (it != handlers.end()) {
        it->second(cmd);
    } else {
        _cli.printError("Unhandled command type.");
    }
}

} // namespace plazza
