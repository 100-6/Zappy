#pragma once
#include <raylib.h>
#include <optional>
#include <utility>
#include <functional>
#include "Core/Types.hpp"
#include "Interfaces/IGameState.hpp"

namespace zappy::graphics {
    using PlayerClickCallback = std::function<void(core::PlayerId)>;
    
    class InputHandler {
    public:
        InputHandler();
        
        void handle_mouse_input(const Camera& camera, int grid_width, int grid_height, bool menu_open = false, interfaces::IGameState* game_state = nullptr);
        
        std::optional<std::pair<int, int>> get_selected_tile() const;
        void set_selected_tile(int x, int y);
        void clear_selected_tile();
        
        void set_player_click_callback(PlayerClickCallback callback) {
            player_click_callback_ = callback;
        }
        
    private:
        std::pair<int, int> screen_to_tile_coordinates(const Camera& camera, Vector2 mouse_pos, int grid_width, int grid_height);
        bool is_valid_tile(int x, int y, int grid_width, int grid_height);
        std::optional<core::PlayerId> get_player_at_position(int tile_x, int tile_y, interfaces::IGameState* game_state);
        
        std::optional<std::pair<int, int>> selected_tile_;
        PlayerClickCallback player_click_callback_;
    };
}
