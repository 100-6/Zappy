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
        
        
        if (is_mouse_over_button(clan_display_button_)) {
            state_.toggle_clan_display();
        }
        
        
        if (is_mouse_over_button(resources_display_button_)) {
            state_.toggle_resources_display();
        }
        
        
        if (is_mouse_over_button(game_stats_display_button_)) {
            state_.toggle_game_stats_display();
        }
        
        
        if (is_mouse_over_button(numbers_display_button_)) {
            state_.toggle_numbers_display();
        }
        
        if (is_mouse_over_button(camera_lock_button_)) {
            state_.toggle_camera_lock();
        }
        
        if (is_mouse_over_button(trees_button_)) {
            state_.toggle_trees();
        }
        
        if (is_mouse_over_button(hitboxes_button_)) {
            state_.toggle_hitboxes();
        }
        
        if (is_mouse_over_button(grass_button_)) {
            state_.toggle_grass();
        }
        
        if (is_mouse_over_button(mode_2d_button_)) {
            state_.toggle_2d_mode();
        }
    }
    
    void EscapeMenu::calculate_layout() {
        screen_width_ = GetScreenWidth();
        screen_height_ = GetScreenHeight();
        
        
        panel_width_ = 400;
        panel_height_ = 820;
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
        
        clan_display_button_ = {
            screen_width_ / 2 - 140, first_button_y + 60, 280, 45,
            state_.is_clan_display_enabled() ? "Affichage Clans: ON" : "Affichage Clans: OFF"
        };
        
        resources_display_button_ = {
            screen_width_ / 2 - 140, first_button_y + 120, 280, 45,
            state_.is_resources_display_enabled() ? "Affichage Ressources: ON" : "Affichage Ressources: OFF"
        };
        
        game_stats_display_button_ = {
            screen_width_ / 2 - 140, first_button_y + 180, 280, 45,
            state_.is_game_stats_display_enabled() ? "Statistiques Jeu: ON" : "Statistiques Jeu: OFF"
        };
        
        numbers_display_button_ = {
            screen_width_ / 2 - 140, first_button_y + 240, 280, 45,
            state_.are_numbers_displayed() ? "Affichage Chiffres: ON" : "Affichage Chiffres: OFF"
        };
        
        camera_lock_button_ = {
            screen_width_ / 2 - 140, first_button_y + 300, 280, 45,
            state_.is_camera_locked() ? "Verrouillage Caméra: ON" : "Verrouillage Caméra: OFF"
        };
        
        trees_button_ = {
            screen_width_ / 2 - 140, first_button_y + 360, 280, 45,
            state_.are_trees_enabled() ? "Arbres: ON" : "Arbres: OFF"
        };
        
        hitboxes_button_ = {
            screen_width_ / 2 - 140, first_button_y + 420, 280, 45,
            state_.are_hitboxes_enabled() ? "Hitboxes: ON" : "Hitboxes: OFF"
        };
        
        grass_button_ = {
            screen_width_ / 2 - 140, first_button_y + 480, 280, 45,
            state_.is_grass_enabled() ? "Herbe: ON" : "Herbe: OFF"
        };
        
        mode_2d_button_ = {
            screen_width_ / 2 - 140, first_button_y + 540, 280, 45,
            state_.is_2d_mode_enabled() ? "Mode 2D: ON" : "Mode 2D: OFF"
        };
        
        keybinds_button_ = {
            screen_width_ / 2 - 140, first_button_y + 600, 280, 45,
            "Raccourcis Clavier"
        };
        
        quit_button_ = {
            screen_width_ / 2 - 110, first_button_y + 660, 220, 50,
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
        
        
        bool clan_hovered = is_mouse_over_button(clan_display_button_);
        Color clan_base, clan_highlight, clan_border;
        
        if (state_.is_clan_display_enabled()) {
            
            clan_base = clan_hovered ? (Color){46, 125, 50, 255} : (Color){34, 139, 34, 255};
            clan_highlight = clan_hovered ? (Color){66, 145, 70, 255} : (Color){54, 159, 54, 255};
            clan_border = (Color){107, 142, 35, 255}; 
        } else {
            
            clan_base = clan_hovered ? (Color){180, 102, 65, 255} : (Color){160, 82, 45, 255};
            clan_highlight = clan_hovered ? (Color){200, 122, 85, 255} : (Color){180, 102, 65, 255};
            clan_border = (Color){139, 69, 19, 255}; 
        }
        
        renderer_.render_button(clan_display_button_.x, clan_display_button_.y, clan_display_button_.width, clan_display_button_.height,
                               clan_display_button_.text, clan_hovered, clan_base, clan_highlight, clan_border);
        
        
        bool resources_hovered = is_mouse_over_button(resources_display_button_);
        Color resources_base, resources_highlight, resources_border;
        
        if (state_.is_resources_display_enabled()) {
            
            resources_base = resources_hovered ? (Color){46, 125, 50, 255} : (Color){34, 139, 34, 255};
            resources_highlight = resources_hovered ? (Color){66, 145, 70, 255} : (Color){54, 159, 54, 255};
            resources_border = (Color){107, 142, 35, 255}; 
        } else {
            
            resources_base = resources_hovered ? (Color){180, 102, 65, 255} : (Color){160, 82, 45, 255};
            resources_highlight = resources_hovered ? (Color){200, 122, 85, 255} : (Color){180, 102, 65, 255};
            resources_border = (Color){139, 69, 19, 255}; 
        }
        
        renderer_.render_button(resources_display_button_.x, resources_display_button_.y, resources_display_button_.width, resources_display_button_.height,
                               resources_display_button_.text, resources_hovered, resources_base, resources_highlight, resources_border);
        
        
        bool game_stats_hovered = is_mouse_over_button(game_stats_display_button_);
        Color game_stats_base, game_stats_highlight, game_stats_border;
        
        if (state_.is_game_stats_display_enabled()) {
            
            game_stats_base = game_stats_hovered ? (Color){46, 125, 50, 255} : (Color){34, 139, 34, 255};
            game_stats_highlight = game_stats_hovered ? (Color){66, 145, 70, 255} : (Color){54, 159, 54, 255};
            game_stats_border = (Color){107, 142, 35, 255}; 
        } else {
            
            game_stats_base = game_stats_hovered ? (Color){180, 102, 65, 255} : (Color){160, 82, 45, 255};
            game_stats_highlight = game_stats_hovered ? (Color){200, 122, 85, 255} : (Color){180, 102, 65, 255};
            game_stats_border = (Color){139, 69, 19, 255}; 
        }
        
        renderer_.render_button(game_stats_display_button_.x, game_stats_display_button_.y, game_stats_display_button_.width, game_stats_display_button_.height,
                               game_stats_display_button_.text, game_stats_hovered, game_stats_base, game_stats_highlight, game_stats_border);
        
        
        bool numbers_hovered = is_mouse_over_button(numbers_display_button_);
        Color numbers_base, numbers_highlight, numbers_border;
        
        if (state_.are_numbers_displayed()) {
            
            numbers_base = numbers_hovered ? (Color){46, 125, 50, 255} : (Color){34, 139, 34, 255};
            numbers_highlight = numbers_hovered ? (Color){66, 145, 70, 255} : (Color){54, 159, 54, 255};
            numbers_border = (Color){107, 142, 35, 255}; 
        } else {
            
            numbers_base = numbers_hovered ? (Color){180, 102, 65, 255} : (Color){160, 82, 45, 255};
            numbers_highlight = numbers_hovered ? (Color){200, 122, 85, 255} : (Color){180, 102, 65, 255};
            numbers_border = (Color){139, 69, 19, 255}; 
        }
        
        renderer_.render_button(numbers_display_button_.x, numbers_display_button_.y, numbers_display_button_.width, numbers_display_button_.height,
                               numbers_display_button_.text, numbers_hovered, numbers_base, numbers_highlight, numbers_border);
        
        bool camera_lock_hovered = is_mouse_over_button(camera_lock_button_);
        Color camera_lock_base, camera_lock_highlight, camera_lock_border;
        
        if (state_.is_camera_locked()) {
            camera_lock_base = camera_lock_hovered ? (Color){30, 144, 255, 255} : (Color){70, 130, 180, 255};
            camera_lock_highlight = camera_lock_hovered ? (Color){50, 164, 255, 255} : (Color){90, 150, 200, 255};
            camera_lock_border = (Color){65, 105, 225, 255}; 
        } else {
            camera_lock_base = camera_lock_hovered ? (Color){180, 102, 65, 255} : (Color){160, 82, 45, 255};
            camera_lock_highlight = camera_lock_hovered ? (Color){200, 122, 85, 255} : (Color){180, 102, 65, 255};
            camera_lock_border = (Color){139, 69, 19, 255}; 
        }
        
        renderer_.render_button(camera_lock_button_.x, camera_lock_button_.y, camera_lock_button_.width, camera_lock_button_.height,
                               camera_lock_button_.text, camera_lock_hovered, camera_lock_base, camera_lock_highlight, camera_lock_border);
        
        bool trees_hovered = is_mouse_over_button(trees_button_);
        Color trees_base, trees_highlight, trees_border;
        
        if (state_.are_trees_enabled()) {
            trees_base = trees_hovered ? (Color){46, 125, 50, 255} : (Color){34, 139, 34, 255};
            trees_highlight = trees_hovered ? (Color){66, 145, 70, 255} : (Color){54, 159, 54, 255};
            trees_border = (Color){107, 142, 35, 255}; 
        } else {
            trees_base = trees_hovered ? (Color){180, 102, 65, 255} : (Color){160, 82, 45, 255};
            trees_highlight = trees_hovered ? (Color){200, 122, 85, 255} : (Color){180, 102, 65, 255};
            trees_border = (Color){139, 69, 19, 255}; 
        }
        
        renderer_.render_button(trees_button_.x, trees_button_.y, trees_button_.width, trees_button_.height,
                               trees_button_.text, trees_hovered, trees_base, trees_highlight, trees_border);
        
        bool hitboxes_hovered = is_mouse_over_button(hitboxes_button_);
        Color hitboxes_base, hitboxes_highlight, hitboxes_border;
        
        if (state_.are_hitboxes_enabled()) {
            hitboxes_base = hitboxes_hovered ? (Color){46, 125, 50, 255} : (Color){34, 139, 34, 255};
            hitboxes_highlight = hitboxes_hovered ? (Color){66, 145, 70, 255} : (Color){54, 159, 54, 255};
            hitboxes_border = (Color){107, 142, 35, 255}; 
        } else {
            hitboxes_base = hitboxes_hovered ? (Color){180, 102, 65, 255} : (Color){160, 82, 45, 255};
            hitboxes_highlight = hitboxes_hovered ? (Color){200, 122, 85, 255} : (Color){180, 102, 65, 255};
            hitboxes_border = (Color){139, 69, 19, 255}; 
        }
        
        renderer_.render_button(hitboxes_button_.x, hitboxes_button_.y, hitboxes_button_.width, hitboxes_button_.height,
                               hitboxes_button_.text, hitboxes_hovered, hitboxes_base, hitboxes_highlight, hitboxes_border);
        
        bool grass_hovered = is_mouse_over_button(grass_button_);
        Color grass_base, grass_highlight, grass_border;
        
        if (state_.is_grass_enabled()) {
            grass_base = grass_hovered ? (Color){46, 125, 50, 255} : (Color){34, 139, 34, 255};
            grass_highlight = grass_hovered ? (Color){66, 145, 70, 255} : (Color){54, 159, 54, 255};
            grass_border = (Color){107, 142, 35, 255}; 
        } else {
            grass_base = grass_hovered ? (Color){180, 102, 65, 255} : (Color){160, 82, 45, 255};
            grass_highlight = grass_hovered ? (Color){200, 122, 85, 255} : (Color){180, 102, 65, 255};
            grass_border = (Color){139, 69, 19, 255}; 
        }
        
        renderer_.render_button(grass_button_.x, grass_button_.y, grass_button_.width, grass_button_.height,
                               grass_button_.text, grass_hovered, grass_base, grass_highlight, grass_border);
        
        bool mode_2d_hovered = is_mouse_over_button(mode_2d_button_);
        Color mode_2d_base, mode_2d_highlight, mode_2d_border;
        
        if (state_.is_2d_mode_enabled()) {
            mode_2d_base = mode_2d_hovered ? (Color){46, 125, 50, 255} : (Color){34, 139, 34, 255};
            mode_2d_highlight = mode_2d_hovered ? (Color){66, 145, 70, 255} : (Color){54, 159, 54, 255};
            mode_2d_border = (Color){107, 142, 35, 255}; 
        } else {
            mode_2d_base = mode_2d_hovered ? (Color){180, 102, 65, 255} : (Color){160, 82, 45, 255};
            mode_2d_highlight = mode_2d_hovered ? (Color){200, 122, 85, 255} : (Color){180, 102, 65, 255};
            mode_2d_border = (Color){139, 69, 19, 255}; 
        }
        
        renderer_.render_button(mode_2d_button_.x, mode_2d_button_.y, mode_2d_button_.width, mode_2d_button_.height,
                               mode_2d_button_.text, mode_2d_hovered, mode_2d_base, mode_2d_highlight, mode_2d_border);
    }
    
    bool EscapeMenu::is_mouse_over_button(const ButtonInfo& button) {
        Vector2 mouse_pos = GetMousePosition();
        return (mouse_pos.x >= button.x && mouse_pos.x <= button.x + button.width &&
                mouse_pos.y >= button.y && mouse_pos.y <= button.y + button.height);
    }
} 