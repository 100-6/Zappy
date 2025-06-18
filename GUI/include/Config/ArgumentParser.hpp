#pragma once
#include <string>
#include <optional>
#include <stdexcept>

namespace zappy::config {
    struct Config {
        std::string host = "localhost";
        int port = 4242;
        bool show_help = false;
    };
    
    class ArgumentParser {
    public:
        explicit ArgumentParser(int argc, char** argv);
        
        Config parse();
        void print_usage() const;
        
    private:
        std::optional<std::string> get_option_value(const std::string& option) const;
        bool has_option(const std::string& option) const;
        
        int argc_;
        char** argv_;
        std::string program_name_;
    };
    
    class ArgumentException : public std::runtime_error {
    public:
        explicit ArgumentException(const std::string& message) 
            : std::runtime_error(message) {}
    };
}
