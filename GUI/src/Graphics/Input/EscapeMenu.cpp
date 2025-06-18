#include "Graphics/Input/EscapeMenu.hpp"
#include <iostream>

namespace zappy::graphics {
    EscapeMenu::EscapeMenu(MenuState& state, MenuRenderer& renderer)
        : state_(state), renderer_(renderer) {
    }
    
    void EscapeMenu::render() {
        calculate_layout();
        render_background();
        render_panel();
        render_buttons();
        
        
        renderer_.render_particle_effect(screen_width_, screen_height_);
    }
    
    void EscapeMenu::handle_mouse_clicks() {
        if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) return;
        
        
        if (is_mouse_over_button(debug_button_)) {
            state_.toggle_debug_infos();
        }
        
        
        if (is_mouse_over_button(keybinds_button_)) {
            state_.set_keybinds_shown(true);
            state_.set_keybinds_just_opened(true);
        }
        
        
        if (is_mouse_over_button(quit_button_)) {
            std::cout << "DEBUG: Bouton Quitter cliqué - demande de fermeture" << std::endl;
            state_.request_quit();
        }
    }
    
    void EscapeMenu::calculate_layout() {
        screen_width_ = GetScreenWidth();
        screen_height_ = GetScreenHeight();
        
        
        panel_width_ = 400;
        panel_height_ = 340;
        panel_x_ = screen_width_ / 2 - panel_width_ / 2;
        panel_y_ = screen_height_ / 2 - panel_height_ / 2;
        
        
        int title_y = panel_y_ + 30;
        int instruction_y = title_y + 50;
        int line_y = instruction_y + 35;
        int first_button_y = line_y + 25;
        
        
        debug_button_ = {
            screen_width_ / 2 - 140, first_button_y, 280, 45,
            state_.are_debug_infos_enabled() ? "Infos Debug: ON" : "Infos Debug: OFF"
        };
        
        
        keybinds_button_ = {
            screen_width_ / 2 - 140, first_button_y + 60, 280, 45,
            "Raccourcis Clavier"
        };
        
        
        quit_button_ = {
            screen_width_ / 2 - 110, first_button_y + 130, 220, 50,
            "Quitter le Jeu"
        };
    }
    
    void EscapeMenu::render_background() {
        renderer_.render_gradient_background(screen_width_, screen_height_);
    }
    
    void EscapeMenu::render_panel() {
        
        renderer_.render_panel_with_shadow(panel_x_, panel_y_, panel_width_, panel_height_);
        renderer_.render_panel_borders(panel_x_, panel_y_, panel_width_, panel_height_);
        
        
        const char* title = "Taverne";
        int title_font_size = 36;
        int title_width = MeasureText(title, title_font_size);
        int title_x = screen_width_ / 2 - title_width / 2;
        int title_y = panel_y_ + 30;
        
        
        renderer_.render_title_text(title, title_x, title_y, title_font_size, (Color){218, 165, 32, 255});
        
        
        const char* instruction = "Appuyez sur ECHAP pour continuer";
        int instruction_font_size = 16;
        int instruction_width = MeasureText(instruction, instruction_font_size);
        int instruction_x = screen_width_ / 2 - instruction_width / 2;
        int instruction_y = title_y + 50;
        
        
        renderer_.render_instruction_text(instruction, instruction_x, instruction_y, instruction_font_size, (Color){245, 235, 215, 255});
        
        
        int line_y = instruction_y + 35;
        int line_start_x = panel_x_ + 40;
        int line_end_x = panel_x_ + panel_width_ - 40;
        renderer_.render_gradient_line(line_start_x, line_end_x, line_y, screen_width_);
    }
    
    void EscapeMenu::render_buttons() {
        
        
        bool debug_hovered = is_mouse_over_button(debug_button_);
        Color debug_base, debug_highlight, debug_border;
        
        if (state_.are_debug_infos_enabled()) {
            
            debug_base = debug_hovered ? (Color){46, 125, 50, 255} : (Color){34, 139, 34, 255};
            debug_highlight = debug_hovered ? (Color){66, 145, 70, 255} : (Color){54, 159, 54, 255};
            debug_border = (Color){107, 142, 35, 255}; 
        } else {
            
            debug_base = debug_hovered ? (Color){180, 102, 65, 255} : (Color){160, 82, 45, 255};
            debug_highlight = debug_hovered ? (Color){200, 122, 85, 255} : (Color){180, 102, 65, 255};
            debug_border = (Color){139, 69, 19, 255}; 
        }
        
        renderer_.render_button(debug_button_.x, debug_button_.y, debug_button_.width, debug_button_.height,
                               debug_button_.text, debug_hovered, debug_base, debug_highlight, debug_border);
        
        
        bool keybinds_hovered = is_mouse_over_button(keybinds_button_);
        Color keybinds_base = keybinds_hovered ? (Color){205, 147, 70, 255} : (Color){184, 134, 11, 255}; 
        Color keybinds_highlight = keybinds_hovered ? (Color){225, 167, 90, 255} : (Color){204, 154, 31, 255};
        Color keybinds_border = (Color){218, 165, 32, 255}; 
        
        renderer_.render_button(keybinds_button_.x, keybinds_button_.y, keybinds_button_.width, keybinds_button_.height,
                               keybinds_button_.text, keybinds_hovered, keybinds_base, keybinds_highlight, keybinds_border);
        
        
        bool quit_hovered = is_mouse_over_button(quit_button_);
        Color quit_base = quit_hovered ? (Color){255, 160, 20, 255} : (Color){255, 140, 0, 255}; 
        Color quit_highlight = quit_hovered ? (Color){255, 180, 40, 255} : (Color){255, 160, 20, 255};
        Color quit_border = (Color){205, 133, 63, 255}; 
        
        renderer_.render_button(quit_button_.x, quit_button_.y, quit_button_.width, quit_button_.height,
                               quit_button_.text, quit_hovered, quit_base, quit_highlight, quit_border);
    }
    
    bool EscapeMenu::is_mouse_over_button(const ButtonInfo& button) {
        Vector2 mouse_pos = GetMousePosition();
        return (mouse_pos.x >= button.x && mouse_pos.x <= button.x + button.width &&
                mouse_pos.y >= button.y && mouse_pos.y <= button.y + button.height);
    }
} 