#pragma once
#include "Commands/BaseCommand.hpp"
#include "Interfaces/IGameState.hpp"
#include "Interfaces/IRenderer.hpp"
#include "Core/Types.hpp"

namespace zappy::commands {
    class PlayerIncantationEndCommand : public BaseCommand {
    public:
        PlayerIncantationEndCommand(int x, int y, int result);
        
        void execute(interfaces::IGameState& game_state, interfaces::IRenderer& renderer) override;
        
    private:
        int x_, y_;
        int result_;
    };
} 