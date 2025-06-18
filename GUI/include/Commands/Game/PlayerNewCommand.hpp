#pragma once
#include "Commands/BaseCommand.hpp"
#include "Interfaces/IGameState.hpp"
#include "Interfaces/IRenderer.hpp"

namespace zappy::commands {
    class PlayerNewCommand : public BaseCommand {
    public:
        PlayerNewCommand(core::PlayerId id, int x, int y, core::Direction orientation, 
                        int level, const core::TeamName& team);
        
        void execute(interfaces::IGameState& game_state, interfaces::IRenderer& renderer) override;
        
    private:
        interfaces::Player player_;
    };
}
