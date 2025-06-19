#include "Graphics/UI/ResourceLegendPanel.hpp"
#include "Graphics/UI/UIShapeUtils.hpp"
#include <cmath>

namespace zappy::graphics {
    
    ResourceLegendPanel::ResourceLegendPanel() {
    }
    
    void ResourceLegendPanel::render(int teams_panel_x, int teams_panel_y, int teams_panel_height, 
                                     interfaces::IGameState* game_state, bool show_numbers) {
        
        int panel_x = teams_panel_x;
        int panel_y = teams_panel_y + teams_panel_height + 15; 
        
        
        if (panel_y + PANEL_HEIGHT > GetScreenHeight() - 20) {
            return; 
        }
        
        
        std::array<int, 7> total_resources = {0};
        if (game_state) {
            auto [map_width, map_height] = game_state->get_map_size();
            for (int x = 0; x < map_width; x++) {
                for (int y = 0; y < map_height; y++) {
                    const auto& tile_content = game_state->get_tile(x, y);
                    for (int i = 0; i < 7; i++) {
                        total_resources[i] += tile_content.resources[i];
                    }
                }
            }
        }
        
        
        draw_panel_background(panel_x, panel_y);
        
        
        const char* title = "Ressources";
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
        
        
        int start_y = panel_y + HEADER_HEIGHT + 5;
        for (int i = 0; i < 7; i++) {
            int item_y = start_y + i * (ITEM_HEIGHT + ITEM_SPACING);
            draw_resource_item(get_resource_name(i), get_resource_color(i), 
                             panel_x + PADDING, item_y, total_resources[i], show_numbers);
        }
    }
    
    void ResourceLegendPanel::draw_panel_background(int panel_x, int panel_y) {
        
        UIShapeUtils::draw_rounded_gradient(panel_x, panel_y, PANEL_WIDTH, PANEL_HEIGHT, PANEL_RADIUS,
                                          UIShapeUtils::ClashTheme::background_top,
                                          UIShapeUtils::ClashTheme::background_bottom);
        
        
        UIShapeUtils::draw_rounded_rectangle_lines(panel_x, panel_y, PANEL_WIDTH, PANEL_HEIGHT, 
                                                 PANEL_RADIUS, UIShapeUtils::ClashTheme::border_wood);
        UIShapeUtils::draw_rounded_rectangle_lines(panel_x - 1, panel_y - 1, PANEL_WIDTH + 2, PANEL_HEIGHT + 2, 
                                                 PANEL_RADIUS + 1, (Color){101, 82, 62, 150});
    }
    
    void ResourceLegendPanel::draw_resource_item(const char* name, Color color, int item_x, int item_y, int quantity, bool show_numbers) {
        
        int square_size = 12;
        int square_x = item_x;
        int square_y = item_y + (ITEM_HEIGHT - square_size) / 2;
        
        
        DrawRectangle(square_x + 1, square_y + 1, square_size, square_size, (Color){0, 0, 0, 100});
        
        DrawRectangle(square_x, square_y, square_size, square_size, color);
        
        DrawRectangleLines(square_x, square_y, square_size, square_size, BLACK);
        
        
        int text_x = item_x + square_size + 8;
        int text_y = item_y + (ITEM_HEIGHT - 14) / 2;
        
        
        DrawText(name, text_x + 1, text_y + 1, 14, (Color){0, 0, 0, 120});
        
        DrawText(name, text_x, text_y, 14, UIShapeUtils::ClashTheme::text_parchment);
        
        
        if (show_numbers) {
            char quantity_str[16];
            snprintf(quantity_str, sizeof(quantity_str), "%d", quantity);
            int quantity_width = MeasureText(quantity_str, 14);
            
            int panel_x = item_x - PADDING; 
            int quantity_x = panel_x + PANEL_WIDTH - PADDING - quantity_width;
            
            
            DrawText(quantity_str, quantity_x + 1, text_y + 1, 14, (Color){0, 0, 0, 120});
            
            DrawText(quantity_str, quantity_x, text_y, 14, (Color){218, 165, 32, 255});
        }
    }
    
    Color ResourceLegendPanel::get_resource_color(int resource_type) {
        
        switch (resource_type) {
            case 0: return (Color){255, 215, 0, 255};   
            case 1: return (Color){128, 128, 128, 255}; 
            case 2: return (Color){139, 69, 19, 255};   
            case 3: return (Color){0, 255, 255, 255};   
            case 4: return (Color){255, 0, 255, 255};   
            case 5: return (Color){0, 0, 255, 255};     
            case 6: return (Color){255, 0, 0, 255};     
            default: return WHITE;
        }
    }
    
    const char* ResourceLegendPanel::get_resource_name(int resource_type) {
        switch (resource_type) {
            case 0: return "Food";
            case 1: return "Linemate";
            case 2: return "Deraumere";
            case 3: return "Sibur";
            case 4: return "Mendiane";
            case 5: return "Phiras";
            case 6: return "Thystame";
            default: return "Unknown";
        }
    }
}
