#pragma once
#include <raylib.h>

namespace zappy::graphics {
    
    class GameStatsPanel {
    public:
        GameStatsPanel();
        ~GameStatsPanel() = default;
        
        void render(int teams_panel_x, int teams_panel_y, int teams_panel_height, 
                   int resource_panel_height, int player_count, int egg_count, bool show_numbers = true);
        
    private:
        static constexpr int PANEL_WIDTH = 200;
        static constexpr int PANEL_HEIGHT = 100;
        static constexpr int PADDING = 15;
        static constexpr int ITEM_HEIGHT = 20;
        static constexpr int ITEM_SPACING = 3;
        static constexpr int PANEL_RADIUS = 12;
        static constexpr int HEADER_HEIGHT = 30;
        
        void draw_panel_background(int panel_x, int panel_y);
        void draw_stat_item(const char* label, int value, int item_x, int item_y, bool show_numbers = true);
    };
}
