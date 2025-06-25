#include "Graphics/Rendering/InputHandler.hpp"
#include "Core/Types.hpp"
#include <cmath>

namespace zappy::graphics {
    InputHandler::InputHandler() {
    }
    
    void InputHandler::handle_mouse_input(const Camera& camera, int grid_width, int grid_height, bool menu_open, interfaces::IGameState* game_state) {
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && !menu_open) {
            Vector2 mouse_pos = GetMousePosition();
            auto [tile_x, tile_y] = screen_to_tile_coordinates(camera, mouse_pos, grid_width, grid_height);
            
            if (is_valid_tile(tile_x, tile_y, grid_width, grid_height)) {
                
                auto player_id = get_player_at_position(tile_x, tile_y, game_state);
                if (player_id.has_value() && player_click_callback_) {
                    
                    player_click_callback_(player_id.value());
                } else {
                    
                    if (selected_tile_.has_value() && selected_tile_.value().first == tile_x && selected_tile_.value().second == tile_y) {
                        clear_selected_tile();
                    } else {
                        set_selected_tile(tile_x, tile_y);
                    }
                }
            } else {
                clear_selected_tile();
            }
        }
    }

    std::optional<std::pair<int, int>> InputHandler::get_selected_tile() const {
        return selected_tile_;
    }

    void InputHandler::set_selected_tile(int x, int y) {
        selected_tile_ = std::make_pair(x, y);
    }

    void InputHandler::clear_selected_tile() {
        selected_tile_.reset();
    }

    std::pair<int, int> InputHandler::screen_to_tile_coordinates(const Camera& camera, Vector2 mouse_pos, int, int) {
        Ray mouse_ray = GetScreenToWorldRay(mouse_pos, camera);
        
        float t = -mouse_ray.position.y / mouse_ray.direction.y;
        
        if (t <= 0) {
            return {-1, -1}; 
        }
        
        Vector3 intersection = {
            mouse_ray.position.x + t * mouse_ray.direction.x,
            0.0f,
            mouse_ray.position.z + t * mouse_ray.direction.z
        };
        
        int tile_x = static_cast<int>(floorf(intersection.x / core::CELL_SIZE + 0.5f));
        int tile_y = static_cast<int>(floorf(intersection.z / core::CELL_SIZE + 0.5f));
        
        return {tile_x, tile_y};
    }

    bool InputHandler::is_valid_tile(int x, int y, int grid_width, int grid_height) {
        return x >= 0 && x < grid_width && y >= 0 && y < grid_height;
    }

    std::optional<core::PlayerId> InputHandler::get_player_at_position(int tile_x, int tile_y, interfaces::IGameState* game_state) {
        if (!game_state) return std::nullopt;
        
        const auto& all_players = game_state->get_all_players();
        for (const auto& [id, player] : all_players) {
            int player_x = static_cast<int>(player.position.x);
            int player_z = static_cast<int>(player.position.z);
            
            if (player_x == tile_x && player_z == tile_y) {
                return id;
            }
        }
        
        return std::nullopt;
    }
}
