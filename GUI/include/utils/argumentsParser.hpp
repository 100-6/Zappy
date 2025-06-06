/*
** EPITECH PROJECT, 2025
** B-YEP-400-PAR-4-1-zappy-eric.le-roux
** File description:
** argumentsParser
*/

#ifndef ARGUMENTSPARSER_HPP_
#define ARGUMENTSPARSER_HPP_

#include <string>
#include <map>

class argumentsParser
{
private:
    int _argc;
    char **_argv;
    std::map<std::string, std::string> _arguments;

    void parseArguments();
    void validateArgumentCount() const;
    void validateArgumentFormat(const std::string& arg) const;
    bool isValidOption(const std::string& option) const;
    void processArgument(int& i);
public:
    std::string getArgument(const std::string& option) const;

    argumentsParser(int ac, char **av);
    ~argumentsParser();
};



#endif
