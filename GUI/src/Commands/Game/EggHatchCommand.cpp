#include "Commands/Game/EggHatchCommand.hpp"
#include "Interfaces/IGameState.hpp"
#include "Core/Types.hpp"

namespace zappy::commands {
    EggHatchCommand::EggHatchCommand(core::EggId egg_id)
        : BaseCommand("ebo"), egg_id_(egg_id) {
    }

    void EggHatchCommand::execute(interfaces::IGameState& game_state, interfaces::IRenderer& ) {
        game_state.remove_egg(egg_id_);
    }
} 