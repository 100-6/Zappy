#include "Graphics/UI/PlayerInventoryPopup.hpp"
#include "Graphics/UI/UIShapeUtils.hpp"
#include <algorithm>

namespace zappy::graphics {
    PlayerInventoryPopup::PlayerInventoryPopup(MenuState& state, MenuRenderer& renderer)
        : state_(state), renderer_(renderer) {
        popup_width_ = PANEL_WIDTH;
        popup_height_ = PANEL_HEIGHT;
    }
    
    void PlayerInventoryPopup::render(interfaces::IGameState* game_state) {
        if (!is_shown() || !game_state || !selected_player_id_.has_value()) return;
        
        auto player_info = gather_player_info(game_state);
        if (!player_info.has_value()) {
            hide();
            return;
        }
        
        calculate_size();
        
        
        renderer_.render_overlay_background(GetScreenWidth(), GetScreenHeight());
        
        
        renderer_.render_panel_with_shadow(popup_x_, popup_y_, popup_width_, popup_height_);
        renderer_.render_panel_borders(popup_x_, popup_y_, popup_width_, popup_height_);
        
        render_content();
        render_header();
        render_player_info(player_info.value());
        render_inventory(player_info.value().inventory);
    }
    
    void PlayerInventoryPopup::handle_input() {
        if (!is_shown()) return;
        
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) || 
            IsKeyPressed(KEY_ESCAPE) ||
            IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
            hide();
        }
    }
    
    void PlayerInventoryPopup::show_player_inventory(core::PlayerId player_id) {
        selected_player_id_ = player_id;
        
        
        if (inventory_request_callback_) {
            inventory_request_callback_(player_id);
        }
    }
    
    void PlayerInventoryPopup::hide() {
        selected_player_id_.reset();
    }
    
    bool PlayerInventoryPopup::is_shown() const {
        return selected_player_id_.has_value();
    }
    
    std::optional<PlayerInventoryPopup::PlayerInventoryInfo> PlayerInventoryPopup::gather_player_info(interfaces::IGameState* game_state) {
        if (!selected_player_id_.has_value()) return std::nullopt;
        
        auto player_opt = game_state->get_player(selected_player_id_.value());
        if (!player_opt.has_value()) return std::nullopt;
        
        const auto& player = player_opt.value();
        PlayerInventoryInfo info;
        info.id = player.id;
        info.team = player.team;
        info.level = player.level;
        info.position = player.position;
        info.inventory = player.inventory;
        info.has_inventory_data = true; 
        
        return info;
    }
    
    void PlayerInventoryPopup::calculate_size() {
        popup_x_ = GetScreenWidth() / 2 - popup_width_ / 2;
        popup_y_ = GetScreenHeight() / 2 - popup_height_ / 2;
    }
    
    void PlayerInventoryPopup::render_content() {
        const char* title = "Inventaire du Joueur";
        int title_font_size = 24;
        int title_width = MeasureText(title, title_font_size);
        int title_x = popup_x_ + popup_width_ / 2 - title_width / 2;
        int title_y = popup_y_ + 15;
        
        renderer_.render_title_text(title, title_x, title_y, title_font_size, (Color){218, 165, 32, 255});
        
        const char* instruction = "Cliquez n'importe où pour fermer";
        int instruction_font_size = 14;
        int instruction_width = MeasureText(instruction, instruction_font_size);
        int instruction_x = popup_x_ + popup_width_ / 2 - instruction_width / 2;
        int instruction_y = title_y + 35;
        
        renderer_.render_instruction_text(instruction, instruction_x, instruction_y, instruction_font_size, (Color){245, 235, 215, 255});
        
        int line_y = instruction_y + 20;
        renderer_.render_gradient_line(popup_x_ + 50, popup_x_ + popup_width_ - 50, line_y, GetScreenWidth());
    }
    
    void PlayerInventoryPopup::render_header() {
        
    }
    
    void PlayerInventoryPopup::render_player_info(const PlayerInventoryInfo& info) {
        int info_start_y = popup_y_ + HEADER_HEIGHT + 30;
        int info_x = popup_x_ + PADDING;
        
        
        std::string player_text = "Joueur #" + std::to_string(info.id) + " (" + info.team + ")";
        DrawText(player_text.c_str(), info_x, info_start_y, 18, (Color){220, 220, 220, 255});
        
        
        std::string level_text = "Niveau: " + std::to_string(info.level);
        DrawText(level_text.c_str(), info_x, info_start_y + 25, 16, (Color){200, 200, 200, 255});
        
        
        std::string pos_text = "Position: (" + std::to_string(static_cast<int>(info.position.x)) + 
                              ", " + std::to_string(static_cast<int>(info.position.z)) + ")";
        DrawText(pos_text.c_str(), info_x, info_start_y + 45, 16, (Color){200, 200, 200, 255});
    }
    
    void PlayerInventoryPopup::render_inventory(const std::array<int, 7>& inventory) {
        int inventory_start_y = popup_y_ + HEADER_HEIGHT + 120;
        int inventory_x = popup_x_ + PADDING;
        
        
        const char* inventory_title = "Inventaire:";
        DrawText(inventory_title, inventory_x, inventory_start_y, 18, (Color){150, 200, 150, 255});
        
        const char* resource_names[] = {
            "Nourriture", "Linemate", "Deraumere", 
            "Sibur", "Mendiane", "Phiras", "Thystame"
        };
        
        Color resource_colors[] = {
            {255, 215, 0, 255},   
            {128, 128, 128, 255}, 
            {139, 69, 19, 255},   
            {0, 255, 255, 255},   
            {255, 0, 255, 255},   
            {0, 0, 255, 255},     
            {255, 0, 0, 255}      
        };
        
        int current_y = inventory_start_y + 30;
        int left_column_x = inventory_x;
        int right_column_x = inventory_x + (popup_width_ - 2 * PADDING) / 2;
        
        for (int i = 0; i < 7; i++) {
            int quantity = inventory[i];
            int item_x = (i < 4) ? left_column_x : right_column_x;
            int item_y = current_y + ((i < 4) ? i : (i - 4)) * INVENTORY_ITEM_HEIGHT;
            
            
            DrawRectangle(item_x, item_y + 4, 12, 12, resource_colors[i]);
            DrawRectangleLines(item_x, item_y + 4, 12, 12, BLACK);
            
            
            std::string item_text = std::string(resource_names[i]) + ": " + std::to_string(quantity);
            Color text_color = (quantity > 0) ? (Color){220, 220, 220, 255} : (Color){120, 120, 120, 255};
            DrawText(item_text.c_str(), item_x + 20, item_y, 16, text_color);
        }
    }
} 