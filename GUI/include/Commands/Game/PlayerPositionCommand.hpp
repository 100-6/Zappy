#pragma once
#include "Commands/BaseCommand.hpp"
#include "Interfaces/IGameState.hpp"
#include "Interfaces/IRenderer.hpp"
#include "Core/Types.hpp"

namespace zappy::commands {
    class PlayerPositionCommand : public BaseCommand {
    public:
        PlayerPositionCommand(core::PlayerId id, int x, int y, core::Direction orientation);
        
        void execute(interfaces::IGameState& game_state, interfaces::IRenderer& renderer) override;
        
    private:
        core::PlayerId player_id_;
        core::Position position_;
        core::Direction orientation_;
    };
}
