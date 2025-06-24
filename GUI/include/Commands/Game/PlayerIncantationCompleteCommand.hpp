#pragma once
#include "Commands/BaseCommand.hpp"
#include "Interfaces/IGameState.hpp"
#include "Interfaces/IRenderer.hpp"
#include "Core/Types.hpp"
#include <vector>

namespace zappy::commands {
    class PlayerIncantationCompleteCommand : public BaseCommand {
    public:
        PlayerIncantationCompleteCommand(int x, int y, int level, const std::vector<core::PlayerId>& player_ids);
        
        void execute(interfaces::IGameState& game_state, interfaces::IRenderer& renderer) override;
        
    private:
        int x_, y_;
        int level_;
        std::vector<core::PlayerId> player_ids_;
    };
} 