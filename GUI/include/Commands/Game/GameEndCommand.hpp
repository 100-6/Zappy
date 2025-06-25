#pragma once
#include "Commands/BaseCommand.hpp"
#include "Interfaces/IGameState.hpp"
#include "Interfaces/IRenderer.hpp"
#include "Core/Types.hpp"

namespace zappy::commands {
    class GameEndCommand : public BaseCommand {
    public:
        explicit GameEndCommand(const core::TeamName& winning_team);
        
        void execute(interfaces::IGameState& game_state, interfaces::IRenderer& renderer) override;
        
    private:
        core::TeamName winning_team_;
    };
}
