/*
** EPITECH PROJECT, 2025
** B-YEP-400-PAR-4-1-zappy-eric.le-roux
** File description:
** main
*/

#include <iostream>
#include <string>
#include "utils/argumentsParser.hpp"

int help() {
    std::cout << "USAGE: ./zappy_gui -p port -h machine" << std::endl;
    return 0;
}

int main(int argc, char* argv[]) {
    try {
        argumentsParser parser(argc, argv);
        if (parser.getArgument("-help") != "") {
            return help();
        }
    } catch(const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 84;
    }
    return 0;
}

