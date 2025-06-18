#pragma once
#include "Interfaces/ICommand.hpp"
#include <string>

namespace zappy::commands {
    class BaseCommand : public interfaces::ICommand {
    public:
        explicit BaseCommand(std::string command_type);
        ~BaseCommand() override = default;
        
        std::string get_command_type() const override;
        
    protected:
        std::string command_type_;
    };
}
