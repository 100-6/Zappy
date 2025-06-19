#include "Commands/Game/EggNewCommand.hpp"
#include "Interfaces/IGameState.hpp"
#include "Core/Types.hpp"

namespace zappy::commands {
    EggNewCommand::EggNewCommand(core::EggId egg_id, core::PlayerId player_id, int x, int y)
        : BaseCommand("enw") {
        egg_.id = egg_id;
        egg_.player_id = player_id;
        egg_.position = {static_cast<float>(x), 0.0f, static_cast<float>(y)};
    }

    void EggNewCommand::execute(interfaces::IGameState& game_state, interfaces::IRenderer& ) {
        game_state.add_egg(egg_);
    }
}
