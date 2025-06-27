#pragma once
#include "Graphics/Input/MenuState.hpp"
#include "Graphics/Input/MenuRenderer.hpp"
#include "Graphics/Input/EscapeMenu.hpp"
#include "Graphics/Input/KeybindsPopup.hpp"
#include "Graphics/Input/PlayerListPopup.hpp"
#include "Graphics/UI/PlayerInventoryPopup.hpp"
#include "Interfaces/IGameState.hpp"
#include <raylib.h>
#include <memory>
#include <functional>
#include <string>

namespace zappy::graphics {
    
    using TimeUnitEditCallback = std::function<void(int)>;
    using CameraLockCallback = std::function<void(bool)>;
    using PlayerInventoryRequestCallback = std::function<void(core::PlayerId)>;
    
    class MenuManager {
    public:
        MenuManager();
        ~MenuManager() = default;
        
        void update();
        void render(interfaces::IGameState* game_state = nullptr);
        
        
        bool is_menu_open() const;
        bool should_quit() const;
        bool are_debug_infos_enabled() const;
        bool are_keybinds_shown() const;
        bool is_player_list_shown() const;
        
        bool is_clan_display_enabled() const;
        bool is_resources_display_enabled() const;
        bool is_game_stats_display_enabled() const;
        bool are_numbers_displayed() const;
        bool is_camera_locked() const;
        bool are_trees_enabled() const;
        bool are_hitboxes_enabled() const;
        bool is_grass_enabled() const;
        bool is_2d_mode_enabled() const;
        
        void toggle_menu();
        
        void update_cursor_state();
        
        
        void set_time_unit_edit_callback(TimeUnitEditCallback callback) { time_unit_edit_callback_ = callback; }
        void set_camera_lock_callback(CameraLockCallback callback) { camera_lock_callback_ = callback; }
        void set_player_inventory_request_callback(PlayerInventoryRequestCallback callback) { 
            player_inventory_popup_->set_inventory_request_callback(callback); 
        }
        
        PlayerListPopup& get_player_list_popup() { return *player_list_popup_; }
        PlayerInventoryPopup& get_player_inventory_popup() { return *player_inventory_popup_; }
        
    private:
        void handle_global_input();
        void handle_time_unit_input();
        void render_time_unit_edit_dialog();
        
        
        std::unique_ptr<MenuState> state_;
        std::unique_ptr<MenuRenderer> renderer_;
        std::unique_ptr<EscapeMenu> escape_menu_;
        std::unique_ptr<KeybindsPopup> keybinds_popup_;
        std::unique_ptr<PlayerListPopup> player_list_popup_;
        std::unique_ptr<PlayerInventoryPopup> player_inventory_popup_;
        
        
        TimeUnitEditCallback time_unit_edit_callback_;
        CameraLockCallback camera_lock_callback_;
        std::string time_unit_input_;
        int current_time_unit_;
    };
} 