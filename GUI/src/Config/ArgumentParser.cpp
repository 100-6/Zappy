#include "Config/ArgumentParser.hpp"
#include <iostream>
#include <stdexcept>

namespace zappy::config {
    ArgumentParser::ArgumentParser(int argc, char** argv) 
        : argc_(argc), argv_(argv) {
        if (argc > 0) {
            program_name_ = argv[0];
        }
    }
    
    Config ArgumentParser::parse() {
        if (argc_ < 2) {
            throw ArgumentException("No arguments provided");
        }
        
        Config config;
        
        if (has_option("-help") || has_option("--help")) {
            config.show_help = true;
            return config;
        }
        
        auto port_str = get_option_value("-p");
        auto host_str = get_option_value("-h");
        
        if (!port_str || !host_str) {
            throw ArgumentException("Missing required arguments: -p port and -h host are required");
        }
        
        try {
            config.port = std::stoi(*port_str);
            config.host = *host_str;
        } catch (const std::exception& e) {
            throw ArgumentException("Invalid port number: " + *port_str);
        }
        
        if (config.port <= 0 || config.port > 65535) {
            throw ArgumentException("Port must be between 1 and 65535");
        }
        
        return config;
    }
    
    void ArgumentParser::print_usage() const {
        std::cout << "USAGE: " << program_name_ << " -p port -h machine\n";
        std::cout << "  -p port     Port number to connect to\n";
        std::cout << "  -h machine  Hostname or IP address of the server\n";
        std::cout << "  -help       Show this help message\n";
    }
    
    std::optional<std::string> ArgumentParser::get_option_value(const std::string& option) const {
        for (int i = 1; i < argc_ - 1; ++i) {
            if (argv_[i] == option) {
                return std::string(argv_[i + 1]);
            }
        }
        return std::nullopt;
    }
    
    bool ArgumentParser::has_option(const std::string& option) const {
        for (int i = 1; i < argc_; ++i) {
            if (argv_[i] == option) {
                return true;
            }
        }
        return false;
    }
}