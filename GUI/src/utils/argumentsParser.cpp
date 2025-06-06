/*
** EPITECH PROJECT, 2025
** B-YEP-400-PAR-4-1-zappy-eric.le-roux
** File description:
** argumentsParser
*/

#include "utils/argumentsParser.hpp"
#include <stdexcept>

argumentsParser::argumentsParser(int ac, char **av)
    : _argc(ac), _argv(av)
{
    if (_argc < 2) {
        throw std::invalid_argument("No arguments provided. Usage: ./zappy_gui -p port -h machine");
    }
    parseArguments();
}

void argumentsParser::validateArgumentCount() const
{
    if (!(_argc == 5 || _argc == 2)) {
        throw std::invalid_argument("Invalid number of arguments. Usage: ./zappy_gui -p port -h machine");
    }
}

void argumentsParser::validateArgumentFormat(const std::string& arg) const
{
    if (arg.empty() || arg[0] != '-') {
        throw std::invalid_argument("Arguments must start with '-'. . Usage: ./zappy_gui -p port -h machine");
    }
}

bool argumentsParser::isValidOption(const std::string& option) const
{
    return (option == "-p" || option == "-h" || option == "-help");
}

void argumentsParser::processArgument(int& i)
{
    std::string option(_argv[i]);
    validateArgumentFormat(option);
    
    if (option == "-help") {
        _arguments[option] = "HELP";
        return;
    }
    if (i + 1 >= _argc) {
        throw std::invalid_argument("Argument " + option + " requires a value. Usage: ./zappy_gui -p port -h machine");
    }
    
    std::string value(_argv[i + 1]);
    
    if (!isValidOption(option)) {
        throw std::invalid_argument("Unknown argument: " + option + ". Usage: ./zappy_gui -p port -h machine");
    }
    
    _arguments[option] = value;
    i++;
}

void argumentsParser::parseArguments()
{
    validateArgumentCount();
    
    for (int i = 1; i < _argc; ++i) {
        processArgument(i);
    }
}

std::string argumentsParser::getArgument(const std::string& option) const
{
    auto it = _arguments.find(option);
    if (it != _arguments.end()) {
        return it->second;
    }
    return "";
}

argumentsParser::~argumentsParser()
{
}