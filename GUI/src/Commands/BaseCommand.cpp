#include "Commands/BaseCommand.hpp"
#include "Interfaces/IGameState.hpp"

namespace zappy::commands {
    BaseCommand::BaseCommand(std::string command_type) 
        : command_type_(std::move(command_type)) {}
    
    std::string BaseCommand::get_command_type() const {
        return command_type_;
    }
}