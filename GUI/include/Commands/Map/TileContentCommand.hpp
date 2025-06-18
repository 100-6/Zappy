#pragma once
#include "Commands/BaseCommand.hpp"
#include "Interfaces/IGameState.hpp"

namespace zappy::commands {
    class TileContentCommand : public BaseCommand {
    public:
        TileContentCommand(int x, int y, const std::array<int, 7>& resources);
        
        void execute(interfaces::IGameState& game_state, interfaces::IRenderer& renderer) override;
        
    private:
        int x_;
        int y_;
        std::array<int, 7> resources_;
    };
}