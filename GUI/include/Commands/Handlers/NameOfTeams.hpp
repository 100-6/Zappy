#pragma once
#include "Commands/BaseCommand.hpp"
#include <iostream>
#include <string>

namespace zappy::commands {
    class NameOfTeams : public BaseCommand {
    public:
        NameOfTeams(std::string team_name);
        
        void execute(interfaces::IGameState& game_state, interfaces::IRenderer& renderer) override;
        
    private:
        std::string _team_name;
    };
}
