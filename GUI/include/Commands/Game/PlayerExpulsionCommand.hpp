#pragma once
#include "Commands/BaseCommand.hpp"
#include "Interfaces/IGameState.hpp"
#include "Interfaces/IRenderer.hpp"
#include "Core/Types.hpp"

namespace zappy::commands {
    class PlayerExpulsionCommand : public BaseCommand {
    public:
        PlayerExpulsionCommand(core::PlayerId ejector_player_id);

        void execute(interfaces::IGameState& game_state, interfaces::IRenderer& renderer) override;

    private:
        core::PlayerId ejector_player_id_;
    };
} 