#include "Commands/Map/TileContentCommand.hpp"
#include "Interfaces/IGameState.hpp"

namespace zappy::commands {
    TileContentCommand::TileContentCommand(int x, int y, const std::array<int, 7>& resources)
        : BaseCommand("bct"), x_(x), y_(y), resources_(resources) {}
    
    void TileContentCommand::execute(interfaces::IGameState& game_state, interfaces::IRenderer& ) {
        interfaces::TileContent content;
        content.resources = resources_;
        game_state.update_tile(x_, y_, content);
    }
}