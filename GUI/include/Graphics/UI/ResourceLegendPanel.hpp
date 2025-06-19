#pragma once
#include <raylib.h>
#include "Interfaces/IGameState.hpp"

namespace zappy::graphics {
    
    class ResourceLegendPanel {
    public:
        ResourceLegendPanel();
        ~ResourceLegendPanel() = default;
        
        void render(int teams_panel_x, int teams_panel_y, int teams_panel_height, 
                   interfaces::IGameState* game_state, bool show_numbers = true);
        
    private:
        static constexpr int PANEL_WIDTH = 200;
        static constexpr int PANEL_HEIGHT = 220;
        static constexpr int PADDING = 15;
        static constexpr int ITEM_HEIGHT = 20;
        static constexpr int ITEM_SPACING = 3;
        static constexpr int PANEL_RADIUS = 12;
        static constexpr int HEADER_HEIGHT = 30;
        
        void draw_panel_background(int panel_x, int panel_y);
        void draw_resource_item(const char* name, Color color, int item_x, int item_y, int quantity, bool show_numbers = true);
        Color get_resource_color(int resource_type);
        const char* get_resource_name(int resource_type);
    };
}
