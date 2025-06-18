#pragma once
#include "Commands/BaseCommand.hpp"

namespace zappy::commands {
    class MapSizeCommand : public BaseCommand {
    public:
        MapSizeCommand(int width, int height);
        
        void execute(interfaces::IGameState& game_state, interfaces::IRenderer& renderer) override;
        
    private:
        int width_;
        int height_;
    };
}
