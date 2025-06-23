#pragma once
#include "Commands/BaseCommand.hpp"
#include "Interfaces/IGameState.hpp"
#include "Interfaces/IRenderer.hpp"
#include "Core/Types.hpp"

namespace zappy::commands {
    class PlayerLevelCommand : public BaseCommand {
    public:
        PlayerLevelCommand(core::PlayerId id, int level);
        
        void execute(interfaces::IGameState& game_state, interfaces::IRenderer& renderer) override;
        
    private:
        core::PlayerId player_id_;
        int level_;
    };
}
