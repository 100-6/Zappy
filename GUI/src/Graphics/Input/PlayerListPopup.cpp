#include "Graphics/Input/PlayerListPopup.hpp"
#include <algorithm>

namespace zappy::graphics {
    PlayerListPopup::PlayerListPopup(MenuState& state, MenuRenderer& renderer)
        : state_(state), renderer_(renderer) {
        
        id_column_width_ = 60;
        team_column_width_ = 120;
        level_column_width_ = 80;
        scroll_offset_ = 0;
        max_visible_players_ = 15;
    }
    
    void PlayerListPopup::render(interfaces::IGameState* game_state) {
        if (!game_state) return;
        
        auto players = gather_player_info(game_state);
        
        calculate_adaptive_size(players);
        
        renderer_.render_overlay_background(GetScreenWidth(), GetScreenHeight());
        
        renderer_.render_panel_with_shadow(popup_x_, popup_y_, popup_width_, popup_height_);
        renderer_.render_panel_borders(popup_x_, popup_y_, popup_width_, popup_height_);
        
        render_content();
        render_header();
        render_player_list(players);
    }
    
    void PlayerListPopup::handle_input() {
        bool can_handle_tab = !state_.is_player_list_just_opened();
        
        if ((IsKeyPressed(KEY_TAB) && can_handle_tab) || 
            IsMouseButtonPressed(MOUSE_BUTTON_LEFT) || 
            IsKeyPressed(KEY_ESCAPE)) {
            state_.set_player_list_shown(false);
            scroll_offset_ = 0; 
        }
        
        
        if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) {
            scroll_offset_ = std::max(0, scroll_offset_ - 1);
        }
        if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) {
            scroll_offset_++;
        }
        
        
        float wheel = GetMouseWheelMove();
        if (wheel != 0.0f) {
            scroll_offset_ = std::max(0, scroll_offset_ - static_cast<int>(wheel));
        }
        
        if (state_.is_player_list_just_opened()) {
            state_.set_player_list_just_opened(false);
        }
    }
    
    void PlayerListPopup::mark_player_as_dead(core::PlayerId player_id) {
        dead_players_.insert(player_id);
    }
    
    void PlayerListPopup::mark_player_as_alive(core::PlayerId player_id) {
        dead_players_.erase(player_id);
    }
    
    bool PlayerListPopup::is_player_dead(core::PlayerId player_id) const {
        return dead_players_.find(player_id) != dead_players_.end();
    }
    
    std::vector<PlayerListPopup::PlayerDisplayInfo> PlayerListPopup::gather_player_info(interfaces::IGameState* game_state) {
        std::vector<PlayerDisplayInfo> players;
        
        const auto& all_players = game_state->get_all_players();
        for (const auto& [id, player] : all_players) {
            PlayerDisplayInfo info;
            info.id = id;
            info.team = player.team;
            info.level = player.level;
            info.is_dead = is_player_dead(id);
            players.push_back(info);
        }
        
        std::sort(players.begin(), players.end(), [](const PlayerDisplayInfo& a, const PlayerDisplayInfo& b) {
            if (a.team != b.team) {
                return a.team < b.team;
            }
            return a.id < b.id;
        });
        
        return players;
    }
    
    void PlayerListPopup::calculate_adaptive_size(const std::vector<PlayerDisplayInfo>& players) {
        int content_width = id_column_width_ + team_column_width_ + level_column_width_ + 120;
        popup_width_ = std::max(500, content_width);
        
        int header_height = 120;
        int player_row_height = 25;
        int padding = 80; 
        
        int visible_players = std::min(static_cast<int>(players.size()), max_visible_players_);
        popup_height_ = header_height + (visible_players * player_row_height) + padding;
        
        popup_x_ = GetScreenWidth() / 2 - popup_width_ / 2;
        popup_y_ = GetScreenHeight() / 2 - popup_height_ / 2;
        
        
        int max_scroll = std::max(0, static_cast<int>(players.size()) - max_visible_players_);
        scroll_offset_ = std::min(scroll_offset_, max_scroll);
    }
    
    void PlayerListPopup::render_content() {
        const char* title = "Liste des Joueurs";
        int title_font_size = 32;
        int title_width = MeasureText(title, title_font_size);
        int title_x = popup_x_ + popup_width_ / 2 - title_width / 2;
        int title_y = popup_y_ + 25;
        
        renderer_.render_title_text(title, title_x, title_y, title_font_size, (Color){218, 165, 32, 255});
        
        const char* instruction = "TAB/ECHAP pour fermer - Fleches/WS/Molette pour defiler";
        int instruction_font_size = 14;
        int instruction_width = MeasureText(instruction, instruction_font_size);
        int instruction_x = popup_x_ + popup_width_ / 2 - instruction_width / 2;
        int instruction_y = title_y + 45;
        
        renderer_.render_instruction_text(instruction, instruction_x, instruction_y, instruction_font_size, (Color){245, 235, 215, 255});
        
        int line_y = instruction_y + 25;
        renderer_.render_gradient_line(popup_x_ + 50, popup_x_ + popup_width_ - 50, line_y, GetScreenWidth());
    }
    
    void PlayerListPopup::render_header() {
        int header_y = popup_y_ + 110;
        int start_x = popup_x_ + 40;
        
        const char* id_header = "ID";
        const char* team_header = "Équipe";
        const char* level_header = "Niveau";
        
        Color header_bg = (Color){40, 40, 40, 200};
        DrawRectangle(start_x - 5, header_y - 5, popup_width_ - 70, 25, header_bg);
        
        DrawText(id_header, start_x, header_y, 16, (Color){255, 215, 0, 255});
        
        int team_x = start_x + id_column_width_;
        DrawText(team_header, team_x, header_y, 16, (Color){255, 215, 0, 255});
        
        int level_x = team_x + team_column_width_;
        DrawText(level_header, level_x, header_y, 16, (Color){255, 215, 0, 255});
    }
    
    void PlayerListPopup::render_player_list(const std::vector<PlayerDisplayInfo>& players) {
        int start_y = popup_y_ + 140;
        int row_height = 25;
        int start_x = popup_x_ + 40;
        
        int start_index = scroll_offset_;
        int end_index = std::min(start_index + max_visible_players_, static_cast<int>(players.size()));
        
        for (int i = start_index; i < end_index; i++) {
            const auto& player = players[i];
            int display_row = i - start_index;
            int current_y = start_y + (display_row * row_height);
            
            Color text_color = player.is_dead ? (Color){255, 80, 80, 255} : (Color){245, 235, 215, 255};
            
            Color row_bg = (display_row % 2 == 0) ? (Color){20, 20, 20, 100} : (Color){30, 30, 30, 100};
            DrawRectangle(start_x - 5, current_y - 2, popup_width_ - 70, row_height, row_bg);
            
            std::string id_str = "#" + std::to_string(player.id);
            DrawText(id_str.c_str(), start_x, current_y, 16, text_color);
            
            int team_x = start_x + id_column_width_;
            DrawText(player.team.c_str(), team_x, current_y, 16, text_color);
            
            int level_x = team_x + team_column_width_;
            std::string level_str = std::to_string(player.level);
            DrawText(level_str.c_str(), level_x, current_y, 16, text_color);
        }
        
        
        if (!players.empty()) {
            std::string count_info = "Joueurs " + std::to_string(start_index + 1) + "-" + 
                                   std::to_string(end_index) + " sur " + std::to_string(players.size());
            
            int info_y = popup_y_ + popup_height_ - 50;
            int info_x = popup_x_ + popup_width_ / 2 - MeasureText(count_info.c_str(), 12) / 2;
            DrawText(count_info.c_str(), info_x, info_y, 12, (Color){160, 160, 160, 255});
            
            
            if (static_cast<int>(players.size()) > max_visible_players_) {
                int scroll_indicator_y = info_y + 15;
                std::string scroll_hint = "";
                
                if (scroll_offset_ > 0) {
                    scroll_hint += "^ ";
                }
                if (end_index < static_cast<int>(players.size())) {
                    scroll_hint += "v";
                }
                
                if (!scroll_hint.empty()) {
                    int scroll_x = popup_x_ + popup_width_ / 2 - MeasureText(scroll_hint.c_str(), 10) / 2;
                    DrawText(scroll_hint.c_str(), scroll_x, scroll_indicator_y, 10, (Color){100, 200, 100, 255});
                }
            }
        }
    }
} 