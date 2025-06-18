#include "Commands/Game/PlayerNewCommand.hpp"
#include "Interfaces/IGameState.hpp"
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
    
    void PlayerNewCommand::execute(interfaces::IGameState& game_state, interfaces::IRenderer& ) {
        game_state.add_player(player_);
    }
}