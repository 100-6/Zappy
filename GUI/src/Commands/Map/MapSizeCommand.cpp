#include "Commands/Map/MapSizeCommand.hpp"
#include "Interfaces/IGameState.hpp"
#include "Interfaces/IRenderer.hpp"

namespace zappy::commands {
    MapSizeCommand::MapSizeCommand(int width, int height)
        : BaseCommand("msz"), width_(width), height_(height) {}
    
    void MapSizeCommand::execute(interfaces::IGameState& game_state, interfaces::IRenderer& renderer) {
        game_state.set_map_size(width_, height_);
        renderer.set_grid_size(width_, height_);
        renderer.update_camera_for_grid();
    }
}