#include "Commands/Game/EggDeathCommand.hpp"
#include "Interfaces/IGameState.hpp"
#include "Core/Types.hpp"

namespace zappy::commands {
    EggDeathCommand::EggDeathCommand(core::EggId egg_id)
        : BaseCommand("edi"), egg_id_(egg_id) {
    }

    void EggDeathCommand::execute(interfaces::IGameState& game_state, interfaces::IRenderer& ) {
        game_state.remove_egg(egg_id_);
    }
} 