#pragma once
#include "Commands/BaseCommand.hpp"
#include "Interfaces/IGameState.hpp"
#include "Interfaces/IRenderer.hpp"
#include "Core/Types.hpp"
#include <array>

namespace zappy::commands {
    class PlayerInventoryCommand : public BaseCommand {
    public:
        PlayerInventoryCommand(core::PlayerId id, int x, int y, const std::array<int, 7>& inventory);
        
        void execute(interfaces::IGameState& game_state, interfaces::IRenderer& renderer) override;
        
    private:
        core::PlayerId player_id_;
        int x_, y_;
        std::array<int, 7> inventory_;
    };
}
