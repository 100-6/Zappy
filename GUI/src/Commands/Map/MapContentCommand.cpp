#include "Commands/Map/MapContentCommand.hpp"
#include "Interfaces/IGameState.hpp"
#include "Interfaces/IRenderer.hpp"

namespace zappy::commands {
    MapContentCommand::MapContentCommand()
        : BaseCommand("mct") {}
    
    void MapContentCommand::execute(interfaces::IGameState& , interfaces::IRenderer& ) {
        std::cout << "Map content requested - waiting for server response" << std::endl;
    }
}
