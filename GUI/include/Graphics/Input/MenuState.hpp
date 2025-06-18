#pragma once

namespace zappy::graphics {
    
    class MenuState {
    public:
        MenuState();
        ~MenuState() = default;
        
        
        bool is_menu_open() const { return menu_open_; }
        void set_menu_open(bool open) { menu_open_ = open; }
        
        
        bool is_keybinds_shown() const { return show_keybinds_; }
        void set_keybinds_shown(bool show) { show_keybinds_ = show; }
        bool is_keybinds_just_opened() const { return keybinds_just_opened_; }
        void set_keybinds_just_opened(bool opened) { keybinds_just_opened_ = opened; }
        
        
        bool are_debug_infos_enabled() const { return debug_infos_enabled_; }
        void toggle_debug_infos() { debug_infos_enabled_ = !debug_infos_enabled_; }
        
        
        bool should_quit() const { return quit_requested_; }
        void request_quit() { quit_requested_ = true; }
        
        
        bool is_escape_key_pressed_last_frame() const { return escape_key_pressed_last_frame_; }
        void set_escape_key_pressed_last_frame(bool pressed) { escape_key_pressed_last_frame_ = pressed; }
        
        
        bool is_time_unit_editing() const { return time_unit_editing_; }
        void set_time_unit_editing(bool editing) { time_unit_editing_ = editing; }
        
    private:
        bool menu_open_;
        bool show_keybinds_;
        bool keybinds_just_opened_;
        bool debug_infos_enabled_;
        bool quit_requested_;
        bool escape_key_pressed_last_frame_;
        bool time_unit_editing_;
    };
} 