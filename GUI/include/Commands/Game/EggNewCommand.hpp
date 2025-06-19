#pragma once
#include "Commands/BaseCommand.hpp"
#include "Interfaces/IGameState.hpp"

namespace zappy::commands {
    class EggNewCommand : public BaseCommand {
    public:
        EggNewCommand(core::EggId egg_id, core::PlayerId player_id, int x, int y);

        void execute(interfaces::IGameState& game_state, interfaces::IRenderer& renderer) override;

    private:
        interfaces::Egg egg_;
    };
}
