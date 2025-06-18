#pragma once
#include "Commands/BaseCommand.hpp"
#include <iostream>

namespace zappy::commands {
    class TimeUnitRequest : public BaseCommand {
    public:
        TimeUnitRequest(int time);
        
        void execute(interfaces::IGameState& game_state, interfaces::IRenderer& renderer) override;
        
    private:
        int _time;
    };
}
