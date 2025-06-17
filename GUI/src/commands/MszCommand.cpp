#include "commands/MszCommand.hpp"
#include "rendering/IRenderer.hpp"
#include <stdexcept>

namespace zappy::commands {
    MszCommand::MszCommand(int width, int height) 
        : width_(width), height_(height) {
        if (!is_valid()) {
            throw std::invalid_argument("Invalid grid dimensions for MSZ command");
        }
    }
    
    void MszCommand::execute(rendering::IRenderer& renderer) {
        if (!is_valid()) {
            return;
        }
        
        rendering::GridConfig config{};
        config.width = width_;
        config.height = height_;
        config.cell_size = 1.0f;
        
        renderer.set_grid_config(config);
        renderer.center_camera_on_grid();
    }
    
    std::string MszCommand::get_type() const {
        return TYPE;
    }
    
    bool MszCommand::is_valid() const {
        return width_ >= MIN_SIZE && width_ <= MAX_SIZE &&
               height_ >= MIN_SIZE && height_ <= MAX_SIZE;
    }
}