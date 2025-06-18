#include "Commands/Game/TimeUnitRequest.hpp"
#include "Interfaces/IGameState.hpp"
#include "Interfaces/IRenderer.hpp"

namespace zappy::commands {
    TimeUnitRequest::TimeUnitRequest(int time)
        : BaseCommand("sgt"), _time(time) {}
    
    void TimeUnitRequest::execute(interfaces::IGameState& game_state, interfaces::IRenderer& renderer) {
        game_state.set_time_unit(_time);
        renderer.set_time_unit(_time);
        std::cout << "Time unit set to: " << _time << std::endl;
    }
}