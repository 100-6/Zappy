#include "Commands/Game/PlayerIncantationCompleteCommand.hpp"
#include "Interfaces/IGameState.hpp"
#include "Core/Types.hpp"
#include <iostream>

namespace zappy::commands {
    PlayerIncantationCompleteCommand::PlayerIncantationCompleteCommand(int x, int y, int level, const std::vector<core::PlayerId>& player_ids)
        : BaseCommand("pic"), x_(x), y_(y), level_(level), player_ids_(player_ids) {
    }
    
    void PlayerIncantationCompleteCommand::execute(interfaces::IGameState& game_state, interfaces::IRenderer& renderer) {
        (void)game_state;
        renderer.add_level_up_effect(x_, y_);
    }
} 