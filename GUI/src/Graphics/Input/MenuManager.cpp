#include "Graphics/Input/MenuManager.hpp"

namespace zappy::graphics {
    MenuManager::MenuManager() {
        
        state_ = std::make_unique<MenuState>();
        renderer_ = std::make_unique<MenuRenderer>();
        escape_menu_ = std::make_unique<EscapeMenu>(*state_, *renderer_);
        keybinds_popup_ = std::make_unique<KeybindsPopup>(*state_, *renderer_);
        player_list_popup_ = std::make_unique<PlayerListPopup>(*state_, *renderer_);
        player_inventory_popup_ = std::make_unique<PlayerInventoryPopup>(*state_, *renderer_);
        
        
        current_time_unit_ = 100; 
        time_unit_input_ = "";
    }
    
    void MenuManager::update() {
        handle_global_input();
        
        
        if (state_->is_time_unit_editing()) {
            handle_time_unit_input();
        }
        
        
        if (state_->is_keybinds_shown()) {
            keybinds_popup_->handle_input();
        }
        
        if (state_->is_player_list_shown()) {
            player_list_popup_->handle_input();
        }
        
        if (player_inventory_popup_->is_shown()) {
            player_inventory_popup_->handle_input();
        }
        
        if (state_->is_menu_open()) {
            bool previous_camera_locked = state_->is_camera_locked();
            
            escape_menu_->handle_mouse_clicks();
            
            bool current_camera_locked = state_->is_camera_locked();
            if (previous_camera_locked != current_camera_locked && camera_lock_callback_) {
                camera_lock_callback_(current_camera_locked);
                update_cursor_state();
            }
        }
    }
    
    void MenuManager::render(interfaces::IGameState* game_state) {
        
        if (state_->is_menu_open()) {
            escape_menu_->render();
        }
        
        
        if (state_->is_keybinds_shown()) {
            keybinds_popup_->render();
        }
        
        if (state_->is_player_list_shown()) {
            player_list_popup_->render(game_state);
        }
        
        if (player_inventory_popup_->is_shown()) {
            player_inventory_popup_->render(game_state);
        }
        
        
        if (state_->is_time_unit_editing()) {
            render_time_unit_edit_dialog();
        }
    }
    
    bool MenuManager::is_menu_open() const {
        return state_->is_menu_open();
    }
    
    bool MenuManager::should_quit() const {
        return state_->should_quit();
    }
    
    bool MenuManager::are_debug_infos_enabled() const {
        return state_->are_debug_infos_enabled();
    }
    
    bool MenuManager::are_keybinds_shown() const {
        return state_->is_keybinds_shown();
    }
    
    bool MenuManager::is_player_list_shown() const {
        return state_->is_player_list_shown();
    }
    
    bool MenuManager::is_clan_display_enabled() const {
        return state_->is_clan_display_enabled();
    }
    
    bool MenuManager::is_resources_display_enabled() const {
        return state_->is_resources_display_enabled();
    }
    
    bool MenuManager::is_game_stats_display_enabled() const {
        return state_->is_game_stats_display_enabled();
    }
    
    bool MenuManager::are_numbers_displayed() const {
        return state_->are_numbers_displayed();
    }
    
    bool MenuManager::is_camera_locked() const {
        return state_->is_camera_locked();
    }
    
    bool MenuManager::are_trees_enabled() const {
        return state_->are_trees_enabled();
    }
    
    bool MenuManager::are_hitboxes_enabled() const {
        return state_->are_hitboxes_enabled();
    }
    
    bool MenuManager::is_grass_enabled() const {
        return state_->is_grass_enabled();
    }
    
    bool MenuManager::is_2d_mode_enabled() const {
        return state_->is_2d_mode_enabled();
    }
    
    void MenuManager::toggle_menu() {
        state_->set_menu_open(!state_->is_menu_open());
        update_cursor_state();
    }
    
    void MenuManager::update_cursor_state() {
        if (state_->is_menu_open() || state_->is_camera_locked()) {
            EnableCursor();
        } else {
            DisableCursor();
        }
    }
    
    void MenuManager::handle_global_input() {
        
        if (IsKeyPressed(KEY_ESCAPE)) {
            if (state_->is_time_unit_editing()) {
                
                state_->set_time_unit_editing(false);
                time_unit_input_ = "";
            } else if (state_->is_keybinds_shown()) {
                
                state_->set_keybinds_shown(false);
            } else {
                
            toggle_menu();
        }
        }
        
        
        if (IsKeyPressed(KEY_T) && !state_->is_menu_open() && !state_->is_keybinds_shown() && !state_->is_time_unit_editing()) {
            state_->set_time_unit_editing(true);
            time_unit_input_ = std::to_string(current_time_unit_);
        }
        
        if (IsKeyPressed(KEY_F) && !state_->is_menu_open() && !state_->is_keybinds_shown() && !state_->is_time_unit_editing()) {
            state_->toggle_camera_lock();
            if (camera_lock_callback_) {
                camera_lock_callback_(state_->is_camera_locked());
            }
            update_cursor_state();
        }
        
        if (IsKeyPressed(KEY_TAB)) {
            if (!state_->is_menu_open() && !state_->is_keybinds_shown() && !state_->is_time_unit_editing()) {
                if (state_->is_player_list_shown()) {
                    state_->set_player_list_shown(false);
                } else {
                    state_->set_player_list_shown(true);
                    state_->set_player_list_just_opened(true);
                }
            }
        }
        
        if (IsKeyPressed(KEY_H) && !state_->is_menu_open() && !state_->is_keybinds_shown() && !state_->is_time_unit_editing()) {
            state_->toggle_hitboxes();
        }
        
        if (IsKeyPressed(KEY_G) && !state_->is_menu_open() && !state_->is_keybinds_shown() && !state_->is_time_unit_editing()) {
            state_->toggle_grass();
        }
        
        if (IsKeyPressed(KEY_V) && !state_->is_menu_open() && !state_->is_keybinds_shown() && !state_->is_time_unit_editing()) {
            state_->toggle_2d_mode();
        }
    }
    
    void MenuManager::handle_time_unit_input() {
        
        int key = GetCharPressed();
        while (key > 0) {
            if ((key >= 48) && (key <= 57) && time_unit_input_.length() < 10) { 
                time_unit_input_ += static_cast<char>(key);
            }
            key = GetCharPressed();
        }
        
        
        if (IsKeyPressed(KEY_BACKSPACE) && !time_unit_input_.empty()) {
            time_unit_input_.pop_back();
        }
        
        
        if (IsKeyPressed(KEY_ENTER)) {
            try {
                int new_time_unit = std::stoi(time_unit_input_);
                if (new_time_unit > 0) {
                    current_time_unit_ = new_time_unit;
                    if (time_unit_edit_callback_) {
                        time_unit_edit_callback_(new_time_unit);
                    }
                }
            } catch (const std::exception&) {
                
            }
            state_->set_time_unit_editing(false);
            time_unit_input_ = "";
        }
    }
    
    void MenuManager::render_time_unit_edit_dialog() {
        int screen_width = GetScreenWidth();
        int screen_height = GetScreenHeight();
        
        
        renderer_->render_overlay_background(screen_width, screen_height);
        
        
        int dialog_width = 400;
        int dialog_height = 150;
        int dialog_x = screen_width / 2 - dialog_width / 2;
        int dialog_y = screen_height / 2 - dialog_height / 2;
        
        
        renderer_->render_panel_with_shadow(dialog_x, dialog_y, dialog_width, dialog_height);
        renderer_->render_panel_borders(dialog_x, dialog_y, dialog_width, dialog_height);
        
        
        const char* title = "Modifier le Time Unit";
        int title_font_size = 24;
        int title_width = MeasureText(title, title_font_size);
        int title_x = dialog_x + dialog_width / 2 - title_width / 2;
        DrawText(title, title_x, dialog_y + 20, title_font_size, {255, 215, 0, 255});
        
        
        const char* instruction = "Entrez la nouvelle valeur:";
        int instr_width = MeasureText(instruction, 16);
        int instr_x = dialog_x + dialog_width / 2 - instr_width / 2;
        DrawText(instruction, instr_x, dialog_y + 60, 16, WHITE);
        
        
        int input_width = 200;
        int input_height = 30;
        int input_x = dialog_x + dialog_width / 2 - input_width / 2;
        int input_y = dialog_y + 85;
        
        DrawRectangle(input_x, input_y, input_width, input_height, WHITE);
        DrawRectangleLines(input_x, input_y, input_width, input_height, {255, 215, 0, 255});
        
        
        std::string display_text = time_unit_input_ + "_";
        int text_width = MeasureText(display_text.c_str(), 20);
        int text_x = input_x + input_width / 2 - text_width / 2;
        DrawText(display_text.c_str(), text_x, input_y + 5, 20, BLACK);
        
        
        const char* controls = "ENTRÉE: Valider | ÉCHAP: Annuler";
        int controls_width = MeasureText(controls, 14);
        int controls_x = dialog_x + dialog_width / 2 - controls_width / 2;
        DrawText(controls, controls_x, dialog_y + dialog_height - 25, 14, LIGHTGRAY);
    }
} 