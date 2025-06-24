#include "Graphics/UI/TileInfoPanel.hpp"
#include "Graphics/UI/UIShapeUtils.hpp"
#include <string>
#include <algorithm>

namespace zappy::graphics {
    TileInfoPanel::TileInfoPanel() {}
    
    void TileInfoPanel::render(interfaces::IGameState* game_state) {
        if (!has_selection() || !game_state) {
            return;
        }
        
        auto [x, y] = selected_tile_.value();
        auto [map_width, map_height] = game_state->get_map_size();
        
        
        if (x < 0 || x >= map_width || y < 0 || y >= map_height) {
            return;
        }
        
        
        int screen_width = GetScreenWidth();
        int panel_x = (screen_width - PANEL_WIDTH) / 2;
        int panel_y = 20; 
        
        render_panel_background(panel_x, panel_y, PANEL_WIDTH, PANEL_HEIGHT);
        render_tile_coordinates(panel_x, panel_y);
        
        const auto& tile_content = game_state->get_tile(x, y);
        
        
        int section_width = (PANEL_WIDTH - PADDING * 2 - SECTION_SPACING * 2) / 3;
        int resources_x = panel_x + PADDING;
        int players_x = resources_x + section_width + SECTION_SPACING;
        int eggs_x = players_x + section_width + SECTION_SPACING;
        int content_start_y = panel_y + HEADER_HEIGHT + 10;
        
        render_tile_resources(tile_content, resources_x, content_start_y);
        render_tile_players(game_state, players_x, content_start_y);
        render_tile_eggs(game_state, eggs_x, content_start_y);
    }
    
    void TileInfoPanel::set_selected_tile(int x, int y) {
        selected_tile_ = std::make_pair(x, y);
    }
    
    void TileInfoPanel::clear_selection() {
        selected_tile_.reset();
    }
    
    bool TileInfoPanel::has_selection() const {
        return selected_tile_.has_value();
    }
    
    std::pair<int, int> TileInfoPanel::get_selected_tile() const {
        if (has_selection()) {
            return selected_tile_.value();
        }
        return {-1, -1};
    }
    
    void TileInfoPanel::render_panel_background(int panel_x, int panel_y, int panel_width, int panel_height) {
        
        UIShapeUtils::draw_rounded_gradient(panel_x, panel_y, panel_width, panel_height, PANEL_RADIUS,
                                          UIShapeUtils::ClashTheme::background_top,
                                          UIShapeUtils::ClashTheme::background_bottom);
        
        
        UIShapeUtils::draw_rounded_rectangle_lines(panel_x, panel_y, panel_width, panel_height, 
                                                 PANEL_RADIUS, UIShapeUtils::ClashTheme::border_wood);
        UIShapeUtils::draw_rounded_rectangle_lines(panel_x - 1, panel_y - 1, panel_width + 2, panel_height + 2, 
                                                 PANEL_RADIUS + 1, (Color){101, 82, 62, 150});
    }
    
    void TileInfoPanel::render_tile_coordinates(int panel_x, int panel_y) {
        if (!has_selection()) return;
        
        auto [x, y] = selected_tile_.value();
        
        
        std::string title = "Case sélectionnée (" + std::to_string(x) + ", " + std::to_string(y) + ")";
        int title_font_size = 20;
        int title_width = MeasureText(title.c_str(), title_font_size);
        int title_x = panel_x + PANEL_WIDTH / 2 - title_width / 2;
        int title_y = panel_y + 10;
        
        
        DrawText(title.c_str(), title_x + 2, title_y + 2, title_font_size, (Color){0, 0, 0, 180});
        
        DrawText(title.c_str(), title_x, title_y, title_font_size, (Color){218, 165, 32, 255});
        
        
        int sep_y = panel_y + HEADER_HEIGHT - 5;
        for (int i = 0; i < PANEL_WIDTH - 20; i++) {
            float alpha = 1.0f - (2.0f * abs(i - (PANEL_WIDTH - 20) / 2) / (PANEL_WIDTH - 20));
            Color line_color = (Color){139, 115, 85, (unsigned char)(alpha * 180)};
            DrawRectangle(panel_x + 10 + i, sep_y, 1, 2, line_color);
        }
    }
    
    void TileInfoPanel::render_tile_resources(const interfaces::TileContent& content, int panel_x, int start_y) {
        
        DrawText("Ressources", panel_x, start_y, 14, (Color){150, 200, 150, 255});
        
        const char* resource_names[] = {
            "Nourriture", "Linemate", "Deraumere", 
            "Sibur", "Mendiane", "Phiras", "Thystame"
        };
        
        Color resource_colors[] = {
            {139, 69, 19, 255},   
            {255, 215, 0, 255},   
            {255, 0, 255, 255},   
            {0, 255, 255, 255},   
            {255, 165, 0, 255},   
            {128, 0, 128, 255},   
            {255, 192, 203, 255}  
        };
        
        int current_y = start_y + 20;
        
        
        for (int i = 0; i < 7; i++) {
            int quantity = content.resources[i];
            if (quantity > 0) {
                
                DrawRectangle(panel_x, current_y + 2, 8, 8, resource_colors[i]);
                DrawRectangleLines(panel_x, current_y + 2, 8, 8, BLACK);
                
                
                std::string resource_text = std::string(resource_names[i]) + ": " + std::to_string(quantity);
                DrawText(resource_text.c_str(), panel_x + 12, current_y, 11, (Color){220, 220, 220, 255});
                current_y += 15;
            }
        }
        
        if (current_y == start_y + 20) {
            DrawText("Aucune ressource", panel_x, current_y, 11, (Color){120, 120, 120, 255});
        }
    }
    
    void TileInfoPanel::render_tile_players(interfaces::IGameState* game_state, int panel_x, int start_y) {
        if (!has_selection() || !game_state) return;
        
        auto [x, y] = selected_tile_.value();
        
        
        auto players_on_tile = std::vector<interfaces::Player>();
        const auto& all_players = game_state->get_all_players();
        
        for (const auto& [id, player] : all_players) {
            if (static_cast<int>(player.position.x) == x && static_cast<int>(player.position.z) == y) {
                players_on_tile.push_back(player);
            }
        }
        
        
        std::string player_title = "Joueurs (" + std::to_string(players_on_tile.size()) + ")";
        DrawText(player_title.c_str(), panel_x, start_y, 14, (Color){150, 150, 200, 255});
        
        int current_y = start_y + 20;
        
        if (players_on_tile.empty()) {
            DrawText("Aucun joueur", panel_x, current_y, 11, (Color){120, 120, 120, 255});
        } else {
            
            int max_display = std::min(static_cast<int>(players_on_tile.size()), 3);
            for (int i = 0; i < max_display; i++) {
                const auto& player = players_on_tile[i];
                std::string player_text = "#" + std::to_string(player.id) + " (" + player.team + ") Nv." + std::to_string(player.level);
                
                DrawText(player_text.c_str(), panel_x, current_y, 11, (Color){200, 200, 200, 255});
                current_y += 15;
            }
            
            if (players_on_tile.size() > 3) {
                std::string more_text = "+" + std::to_string(players_on_tile.size() - 3) + " autres";
                DrawText(more_text.c_str(), panel_x, current_y, 11, (Color){150, 150, 150, 255});
            }
        }
    }
    
    void TileInfoPanel::render_tile_eggs(interfaces::IGameState* game_state, int panel_x, int start_y) {
        if (!has_selection() || !game_state) return;
        
        auto [x, y] = selected_tile_.value();
        
        
        auto eggs_on_tile = std::vector<interfaces::Egg>();
        const auto& all_eggs = game_state->get_eggs();
        
        for (const auto& egg : all_eggs) {
            if (static_cast<int>(egg.position.x) == x && static_cast<int>(egg.position.z) == y) {
                eggs_on_tile.push_back(egg);
            }
        }
        
        
        std::string egg_title = "Oeufs (" + std::to_string(eggs_on_tile.size()) + ")";
        DrawText(egg_title.c_str(), panel_x, start_y, 14, (Color){200, 150, 100, 255});
        
        int current_y = start_y + 20;
        
        if (eggs_on_tile.empty()) {
            DrawText("Aucun Oeuf", panel_x, current_y, 11, (Color){120, 120, 120, 255});
        } else {
            
            int max_display = std::min(static_cast<int>(eggs_on_tile.size()), 4);
            for (int i = 0; i < max_display; i++) {
                const auto& egg = eggs_on_tile[i];
                std::string egg_text = "Oeuf #" + std::to_string(egg.id);
                
                DrawText(egg_text.c_str(), panel_x, current_y, 11, (Color){220, 180, 120, 255});
                current_y += 15;
            }
            
            if (eggs_on_tile.size() > 4) {
                std::string more_text = "+" + std::to_string(eggs_on_tile.size() - 4) + " autres";
                DrawText(more_text.c_str(), panel_x, current_y, 11, (Color){150, 150, 150, 255});
            }
        }
    }
} 