#include "Commands/Game/PlayerNewCommand.hpp"
#include "Interfaces/IGameState.hpp"
#include "Interfaces/IRenderer.hpp"
#include "Core/Types.hpp"

namespace zappy::commands {
    PlayerNewCommand::PlayerNewCommand(core::PlayerId id, int x, int y, core::Direction orientation,
                                     int level, const core::TeamName& team)
        : BaseCommand("pnw") {
        player_.id = id;
        player_.position = {static_cast<float>(x), 0.0f, static_cast<float>(y)};
        player_.orientation = orientation;
        player_.level = level;
        player_.team = team;
    }
    
    void PlayerNewCommand::execute(interfaces::IGameState& game_state, interfaces::IRenderer& renderer) {
        game_state.add_player(player_);
        renderer.notify_player_spawn(player_.id);
    }
}