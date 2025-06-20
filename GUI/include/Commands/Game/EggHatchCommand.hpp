#pragma once
#include "Commands/BaseCommand.hpp"
#include "Interfaces/IGameState.hpp"
#include "Core/Types.hpp"

namespace zappy::commands {
    class EggHatchCommand : public BaseCommand {
    public:
        EggHatchCommand(core::EggId egg_id);

        void execute(interfaces::IGameState& game_state, interfaces::IRenderer& renderer) override;

    private:
        core::EggId egg_id_;
    };
} 