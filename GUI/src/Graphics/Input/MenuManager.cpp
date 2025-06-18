#include "Graphics/Input/MenuManager.hpp"
#include <iostream>

namespace zappy::graphics {
    MenuManager::MenuManager() {
        
        state_ = std::make_unique<MenuState>();
        renderer_ = std::make_unique<MenuRenderer>();
        escape_menu_ = std::make_unique<EscapeMenu>(*state_, *renderer_);
        keybinds_popup_ = std::make_unique<KeybindsPopup>(*state_, *renderer_);
    }
    
    void MenuManager::update() {
        handle_global_input();
        
        
        if (state_->is_keybinds_shown()) {
            keybinds_popup_->handle_input();
        }
        
        if (state_->is_menu_open()) {
            escape_menu_->handle_mouse_clicks();
        }
    }
    
    void MenuManager::render() {
        
        if (state_->is_menu_open()) {
            escape_menu_->render();
        }
        
        
        if (state_->is_keybinds_shown()) {
            keybinds_popup_->render();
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
    
    void MenuManager::toggle_menu() {
        state_->set_menu_open(!state_->is_menu_open());
        
        
        if (state_->is_menu_open()) {
            EnableCursor();
        } else {
            DisableCursor();
        }
    }
    
    void MenuManager::handle_global_input() {
        
        if (IsKeyPressed(KEY_ESCAPE)) {
            if (state_->is_keybinds_shown()) {
                
                state_->set_keybinds_shown(false);
            } else {
                
            toggle_menu();
        }
        }
    }
} 