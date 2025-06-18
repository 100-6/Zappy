#include "Commands/Game/TimeUnitModification.hpp"
#include "Interfaces/IGameState.hpp"
#include "Interfaces/IRenderer.hpp"

namespace zappy::commands {
    TimeUnitModification::TimeUnitModification(int time)
        : BaseCommand("sst"), _time(time) {}
    
    void TimeUnitModification::execute(interfaces::IGameState& game_state, interfaces::IRenderer& renderer) {
        game_state.set_time_unit(_time);
        renderer.set_time_unit(_time);
        std::cout << "Time unit modified to: " << _time << std::endl;
    }
}
