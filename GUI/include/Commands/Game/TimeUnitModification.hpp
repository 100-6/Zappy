#pragma once
#include "Commands/BaseCommand.hpp"
#include <iostream>

namespace zappy::commands {
    class TimeUnitModification : public BaseCommand {
    public:
        TimeUnitModification(int time);
        
        void execute(interfaces::IGameState& game_state, interfaces::IRenderer& renderer) override;
        
    private:
        int _time;
    };
}
