#pragma once
#include "Graphics/Input/MenuState.hpp"
#include "Graphics/Input/MenuRenderer.hpp"
#include <raylib.h>

namespace zappy::graphics {
    
    class KeybindsPopup {
    public:
        KeybindsPopup(MenuState& state, MenuRenderer& renderer);
        ~KeybindsPopup() = default;
        
        void render();
        void handle_input();
        
    private:
        struct KeybindEntry {
            const char* key;
            const char* description;
        };
        
        struct KeybindSection {
            const char* title;
            KeybindEntry* entries;
            int count;
            Color color;
        };
        
        void calculate_adaptive_size();
        void render_content();
        void render_keybind_sections();
        
        MenuState& state_;
        MenuRenderer& renderer_;
        
        
        int popup_width_, popup_height_;
        int popup_x_, popup_y_;
        int max_key_width_, max_desc_width_;
        int left_column_x_, right_column_x_;
        
        
        KeybindEntry camera_keys_[8];
        KeybindEntry interface_keys_[4];
        KeybindSection sections_[2];
    };
} 