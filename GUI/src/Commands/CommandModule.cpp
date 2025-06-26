#include "Commands/CommandModule.hpp"
#include <iostream>
#include <algorithm>

namespace zappy::commands {
    CommandModule::CommandModule() : processed_commands_count_(0) {
        command_factory_ = std::make_unique<CommandFactory>();
    }
    
    std::unique_ptr<interfaces::ICommand> CommandModule::create_command(const std::string& message) {
        auto command = command_factory_->create_command(message);
        if (command) {
            processed_commands_count_++;
        }
        return command;
    }
    
    bool CommandModule::is_command_supported(const std::string& command_type) const {
        const std::vector<std::string> supported = {
            "msz", "bct", "pnw", "ppo", "plv", "pin", "pic", "pie", "enw", "pdi", "edi", "ebo", "pbc", "pex", "tna", "sgt"
        };
        
        return std::find(supported.begin(), supported.end(), command_type) != supported.end();
    }
    
    std::vector<std::string> CommandModule::get_supported_commands() const {
        return {"msz", "bct", "pnw", "ppo", "plv", "pin", "pic", "pie", "enw", "pdi", "edi", "ebo", "pbc", "pex", "tna", "sgt"};
    }
} 