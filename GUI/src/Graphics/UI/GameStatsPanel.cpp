#include "Graphics/UI/GameStatsPanel.hpp"
#include "Graphics/UI/UIShapeUtils.hpp"
#include <string>
#include <cmath>

namespace zappy::graphics {
    
    GameStatsPanel::GameStatsPanel() = default;
    
    void GameStatsPanel::render(int teams_panel_x, int teams_panel_y, int teams_panel_height, 
                               int resource_panel_height, int player_count, int egg_count, bool show_numbers) {
        
        int panel_x = teams_panel_x;
        int panel_y = teams_panel_y + teams_panel_height + resource_panel_height + 25; 
        
        if (panel_y + PANEL_HEIGHT > GetScreenHeight() - 20) {
            return;
        }
        
        draw_panel_background(panel_x, panel_y);
        
        const char* title = "Game Statistics";
        int title_font_size = 18;
        int title_width = MeasureText(title, title_font_size);
        int title_x = panel_x + PANEL_WIDTH / 2 - title_width / 2;
        int title_y = panel_y + 8;
        
        DrawText(title, title_x + 1, title_y + 1, title_font_size, (Color){0, 0, 0, 180});
        
        DrawText(title, title_x, title_y, title_font_size, (Color){218, 165, 32, 255});
        
        int sep_y = panel_y + HEADER_HEIGHT - 3;
        for (int x = 0; x < PANEL_WIDTH - 20; x++) {
            float alpha = 1.0f - (2.0f * std::abs(x - (PANEL_WIDTH - 20) / 2) / (PANEL_WIDTH - 20));
            Color line_color = (Color){139, 115, 85, (unsigned char)(alpha * 180)};
            DrawRectangle(panel_x + 10 + x, sep_y, 1, 2, line_color);
        }
        
        int item_start_y = panel_y + HEADER_HEIGHT + 5;
        
        draw_stat_item("Players", player_count, 
                      panel_x + PADDING, 
                      item_start_y, show_numbers);
        
        draw_stat_item("Eggs", egg_count, 
                      panel_x + PADDING, 
                      item_start_y + ITEM_HEIGHT + ITEM_SPACING, show_numbers);
    }
    
    void GameStatsPanel::draw_panel_background(int panel_x, int panel_y) {
        
        UIShapeUtils::draw_rounded_gradient(panel_x, panel_y, PANEL_WIDTH, PANEL_HEIGHT, PANEL_RADIUS,
                                          UIShapeUtils::ClashTheme::background_top,
                                          UIShapeUtils::ClashTheme::background_bottom);
        
        
        UIShapeUtils::draw_rounded_rectangle_lines(panel_x, panel_y, PANEL_WIDTH, PANEL_HEIGHT, 
                                                 PANEL_RADIUS, UIShapeUtils::ClashTheme::border_wood);
        UIShapeUtils::draw_rounded_rectangle_lines(panel_x - 1, panel_y - 1, PANEL_WIDTH + 2, PANEL_HEIGHT + 2, 
                                                 PANEL_RADIUS + 1, (Color){101, 82, 62, 150});
    }
    
    void GameStatsPanel::draw_stat_item(const char* label, int value, int item_x, int item_y, bool show_numbers) {
        
        DrawText(label, item_x + 1, item_y + 1, 14, (Color){0, 0, 0, 120});
        DrawText(label, item_x, item_y, 14, (Color){200, 200, 200, 255});
        
        
        if (show_numbers) {
            std::string value_str = std::to_string(value);
            int value_width = MeasureText(value_str.c_str(), 14);
            
            int panel_x = item_x - PADDING; 
            int value_x = panel_x + PANEL_WIDTH - PADDING - value_width;
            
            
            DrawText(value_str.c_str(), value_x + 1, item_y + 1, 14, (Color){0, 0, 0, 120});
            
            DrawText(value_str.c_str(), value_x, item_y, 14, (Color){218, 165, 32, 255});
        }
    }
}
