#pragma once


#include "Commands/CommandFactory.hpp"
#include "Commands/Handlers/NameOfTeams.hpp"
#include "Commands/Map/MapSizeCommand.hpp"
#include "Commands/Map/TileContentCommand.hpp"
#include "Commands/Game/PlayerNewCommand.hpp"
#include "Interfaces/ICommandFactory.hpp"
#include <memory>
#include <string>

namespace zappy::commands {
    
    class CommandModule {
    public:
        CommandModule();
        ~CommandModule() = default;
        
        
        std::unique_ptr<interfaces::ICommand> create_command(const std::string& message);
        
        
        size_t get_processed_commands_count() const { return processed_commands_count_; }
        void reset_statistics() { processed_commands_count_ = 0; }
        
        
        bool is_command_supported(const std::string& command_type) const;
        std::vector<std::string> get_supported_commands() const;
        
    private:
        std::unique_ptr<interfaces::ICommandFactory> command_factory_;
        size_t processed_commands_count_;
    };
} 