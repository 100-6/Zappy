#pragma once
#include "Interfaces/IGameState.hpp"
#include "ModelManager.hpp"
#include <raylib.h>

namespace zappy::graphics {
    class EntityRenderer {
    public:
        EntityRenderer(interfaces::IGameState* game_state, const ModelManager& model_manager);
        
        void render_players();
        void render_eggs();
        void render_trees(int grid_width, int grid_height);
        void render_resources_on_tile(Vector3 position, const interfaces::TileContent& content);
        
        void set_game_state(interfaces::IGameState* game_state) { game_state_ = game_state; }
        void set_trees_enabled(bool enabled) { trees_enabled_ = enabled; }
        bool are_trees_enabled() const { return trees_enabled_; }
        
    private:
        Color get_resource_color(int resource_type);
        Vector3 get_resource_position_offset(int resource_type);
        
        interfaces::IGameState* game_state_;
        const ModelManager& model_manager_;
        bool trees_enabled_;
    };
}
