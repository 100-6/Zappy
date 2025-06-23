#include "Commands/Game/PlayerDeathCommand.hpp"
#include "Interfaces/IGameState.hpp"
#include "Interfaces/IRenderer.hpp"
#include "Core/Types.hpp"

namespace zappy::commands {
    PlayerDeathCommand::PlayerDeathCommand(core::PlayerId player_id)
        : BaseCommand("pdi"), player_id_(player_id) {
    }

    void PlayerDeathCommand::execute(interfaces::IGameState& game_state, interfaces::IRenderer& renderer) {
        game_state.remove_player(player_id_);
        renderer.notify_player_death(player_id_);
    }
} 