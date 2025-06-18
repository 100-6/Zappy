#pragma once
#include "Commands/BaseCommand.hpp"
#include <iostream>

namespace zappy::commands {
    class MapContentCommand : public BaseCommand {
    public:
        MapContentCommand();
        
        void execute(interfaces::IGameState& game_state, interfaces::IRenderer& renderer) override;
    };
}
