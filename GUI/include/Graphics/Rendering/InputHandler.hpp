#pragma once
#include <raylib.h>
#include <optional>
#include <utility>

namespace zappy::graphics {
    class InputHandler {
    public:
        InputHandler();
        
        void handle_mouse_input(const Camera& camera, int grid_width, int grid_height, bool menu_open = false);
        
        std::optional<std::pair<int, int>> get_selected_tile() const;
        void set_selected_tile(int x, int y);
        void clear_selected_tile();
        
    private:
        std::pair<int, int> screen_to_tile_coordinates(const Camera& camera, Vector2 mouse_pos, int grid_width, int grid_height);
        bool is_valid_tile(int x, int y, int grid_width, int grid_height);
        
        std::optional<std::pair<int, int>> selected_tile_;
    };
}
