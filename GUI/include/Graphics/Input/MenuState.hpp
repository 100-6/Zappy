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
        
        
        bool is_clan_display_enabled() const { return clan_display_enabled_; }
        void toggle_clan_display() { clan_display_enabled_ = !clan_display_enabled_; }
        
        bool is_resources_display_enabled() const { return resources_display_enabled_; }
        void toggle_resources_display() { resources_display_enabled_ = !resources_display_enabled_; }
        
        bool is_game_stats_display_enabled() const { return game_stats_display_enabled_; }
        void toggle_game_stats_display() { game_stats_display_enabled_ = !game_stats_display_enabled_; }
        
        
        bool are_numbers_displayed() const { return numbers_displayed_; }
        void toggle_numbers_display() { numbers_displayed_ = !numbers_displayed_; }
        
        bool is_camera_locked() const { return camera_locked_; }
        void toggle_camera_lock() { camera_locked_ = !camera_locked_; }
        
        bool is_player_list_shown() const { return show_player_list_; }
        void set_player_list_shown(bool show) { show_player_list_ = show; }
        bool is_player_list_just_opened() const { return player_list_just_opened_; }
        void set_player_list_just_opened(bool opened) { player_list_just_opened_ = opened; }
        
        bool are_trees_enabled() const { return trees_enabled_; }
        void toggle_trees() { trees_enabled_ = !trees_enabled_; }
        
        bool are_hitboxes_enabled() const { return hitboxes_enabled_; }
        void toggle_hitboxes() { hitboxes_enabled_ = !hitboxes_enabled_; }
        
        bool is_grass_enabled() const { return grass_enabled_; }
        void toggle_grass() { grass_enabled_ = !grass_enabled_; }
        
        bool is_2d_mode_enabled() const { return mode_2d_enabled_; }
        void toggle_2d_mode() { mode_2d_enabled_ = !mode_2d_enabled_; }
        
    private:
        bool menu_open_;
        bool show_keybinds_;
        bool keybinds_just_opened_;
        bool debug_infos_enabled_;
        bool quit_requested_;
        bool escape_key_pressed_last_frame_;
        bool time_unit_editing_;
        bool clan_display_enabled_;
        bool resources_display_enabled_;
        bool game_stats_display_enabled_;
        bool numbers_displayed_;
        bool camera_locked_;
        bool show_player_list_;
        bool player_list_just_opened_;
        bool trees_enabled_;
        bool hitboxes_enabled_;
        bool grass_enabled_;
        bool mode_2d_enabled_;
    };
} 