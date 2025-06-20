#pragma once
#include "Commands/BaseCommand.hpp"
#include "Interfaces/IGameState.hpp"
#include "Core/Types.hpp"

namespace zappy::commands {
    class PlayerDeathCommand : public BaseCommand {
    public:
        PlayerDeathCommand(core::PlayerId player_id);

        void execute(interfaces::IGameState& game_state, interfaces::IRenderer& renderer) override;

    private:
        core::PlayerId player_id_;
    };
} 