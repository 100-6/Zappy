#pragma once
#include "Graphics/Input/MenuState.hpp"
#include "Graphics/Input/MenuRenderer.hpp"
#include "Graphics/Input/EscapeMenu.hpp"
#include "Graphics/Input/KeybindsPopup.hpp"
#include <raylib.h>
#include <memory>
#include <functional>
#include <string>

namespace zappy::graphics {
    
    using TimeUnitEditCallback = std::function<void(int)>;
    using CameraLockCallback = std::function<void(bool)>;
    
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
        
        bool is_clan_display_enabled() const;
        bool is_resources_display_enabled() const;
        bool is_game_stats_display_enabled() const;
        bool are_numbers_displayed() const;
        bool is_camera_locked() const;
        
        void toggle_menu();
        
        // Update cursor state based on menu and camera lock status
        void update_cursor_state();
        
        
        void set_time_unit_edit_callback(TimeUnitEditCallback callback) { time_unit_edit_callback_ = callback; }
        void set_camera_lock_callback(CameraLockCallback callback) { camera_lock_callback_ = callback; }
        
    private:
        void handle_global_input();
        void handle_time_unit_input();
        void render_time_unit_edit_dialog();
        
        
        std::unique_ptr<MenuState> state_;
        std::unique_ptr<MenuRenderer> renderer_;
        std::unique_ptr<EscapeMenu> escape_menu_;
        std::unique_ptr<KeybindsPopup> keybinds_popup_;
        
        
        TimeUnitEditCallback time_unit_edit_callback_;
        CameraLockCallback camera_lock_callback_;
        std::string time_unit_input_;
        int current_time_unit_;
    };
} 