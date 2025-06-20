#pragma once
#include "Commands/BaseCommand.hpp"
#include "Interfaces/IGameState.hpp"
#include "Core/Types.hpp"

namespace zappy::commands {
    class EggDeathCommand : public BaseCommand {
    public:
        EggDeathCommand(core::EggId egg_id);

        void execute(interfaces::IGameState& game_state, interfaces::IRenderer& renderer) override;

    private:
        core::EggId egg_id_;
    };
} 