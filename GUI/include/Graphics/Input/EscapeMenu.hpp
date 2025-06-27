#pragma once
#include "Graphics/Input/MenuState.hpp"
#include "Graphics/Input/MenuRenderer.hpp"
#include <raylib.h>

namespace zappy::graphics {
    
    class EscapeMenu {
    public:
        EscapeMenu(MenuState& state, MenuRenderer& renderer);
        ~EscapeMenu() = default;
        
        void render();
        void handle_mouse_clicks();
        
    private:
        struct ButtonInfo {
            int x, y, width, height;
            const char* text;
        };
        
        void calculate_layout();
        void render_background();
        void render_panel();
        void render_buttons();
        
        bool is_mouse_over_button(const ButtonInfo& button);
        
        MenuState& state_;
        MenuRenderer& renderer_;
        
        
        int screen_width_, screen_height_;
        int panel_x_, panel_y_, panel_width_, panel_height_;
        ButtonInfo debug_button_, keybinds_button_, quit_button_;
        ButtonInfo clan_display_button_, resources_display_button_, game_stats_display_button_;
        ButtonInfo numbers_display_button_, camera_lock_button_, trees_button_, hitboxes_button_, grass_button_, mode_2d_button_;
    };
} 