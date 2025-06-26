#include "Commands/Game/PlayerIncantationEndCommand.hpp"
#include "Interfaces/IGameState.hpp"
#include "Core/Types.hpp"

namespace zappy::commands {
    PlayerIncantationEndCommand::PlayerIncantationEndCommand(int x, int y, int result)
        : BaseCommand("pie"), x_(x), y_(y), result_(result) {
    }
    
    void PlayerIncantationEndCommand::execute(interfaces::IGameState& game_state, interfaces::IRenderer& renderer) {
        (void)game_state;
        (void)renderer;
        printf("DEBUG: PlayerIncantationEndCommand executed at (%d, %d) - keeping effect visible\n", x_, y_);
        // Don't remove the effect immediately, let it fade out naturally after 10 seconds
        // renderer.remove_level_up_effect(x_, y_);
    }
} 