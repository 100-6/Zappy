#pragma once
#include "Commands/BaseCommand.hpp"
#include "Interfaces/IGameState.hpp"
#include "Interfaces/IRenderer.hpp"
#include "Core/Types.hpp"
#include <string>

namespace zappy::commands {
    class PlayerBroadcastCommand : public BaseCommand {
    public:
        PlayerBroadcastCommand(core::PlayerId player_id, const std::string& message);
        
        void execute(interfaces::IGameState& game_state, interfaces::IRenderer& renderer) override;
        
    private:
        core::PlayerId player_id_;
        std::string message_;
    };
} 