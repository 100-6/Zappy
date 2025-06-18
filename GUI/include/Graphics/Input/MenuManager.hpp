#pragma once
#include "Graphics/Input/MenuState.hpp"
#include "Graphics/Input/MenuRenderer.hpp"
#include "Graphics/Input/EscapeMenu.hpp"
#include "Graphics/Input/KeybindsPopup.hpp"
#include <raylib.h>
#include <memory>

namespace zappy::graphics {
    
    class MenuManager {
    public:
        MenuManager();
        ~MenuManager() = default;
        
        void update();
        void render();
        
        
        bool is_menu_open() const;
        bool should_quit() const;
        bool are_debug_infos_enabled() const;
        bool are_keybinds_shown() const;
        
        void toggle_menu();
        
    private:
        void handle_global_input();
        
        
        std::unique_ptr<MenuState> state_;
        std::unique_ptr<MenuRenderer> renderer_;
        std::unique_ptr<EscapeMenu> escape_menu_;
        std::unique_ptr<KeybindsPopup> keybinds_popup_;
    };
} 