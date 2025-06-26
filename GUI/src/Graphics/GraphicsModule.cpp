#include "Graphics/GraphicsModule.hpp"
#include "Core/Types.hpp"
#include <raymath.h>
#include <iostream>

namespace zappy::graphics {
    GraphicsModule::GraphicsModule(interfaces::IGameState* game_state)
        : game_state_(game_state), grid_width_(0), grid_height_(0), initialized_(false) {
        
        
        menu_manager_ = std::make_unique<MenuManager>();
        camera_controller_ = std::make_unique<CameraController>();
        ui_renderer_ = std::make_unique<UIRenderer>();
        scene_renderer_ = std::make_unique<SceneRenderer>(game_state);
        
        
        menu_manager_->set_time_unit_edit_callback([this](int time_unit) {
            if (network_command_callback_) {
                network_command_callback_("sst " + std::to_string(time_unit));
            }
        });
        menu_manager_->set_camera_lock_callback([this](bool locked) {
            camera_controller_->set_camera_locked(locked);
        });
        
        
        scene_renderer_->set_player_click_callback([this](core::PlayerId player_id) {
            if (menu_manager_) {
                menu_manager_->get_player_inventory_popup().show_player_inventory(player_id);
            }
        });
    }
    
    bool GraphicsModule::initialize(int width, int height, const std::string& title) {
        InitWindow(width, height, title.c_str());
        SetTargetFPS(60);
        DisableCursor();
        
        
        SetExitKey(0);
        
        initialized_ = true;
        return true;
    }
    
    void GraphicsModule::shutdown() {
        if (initialized_) {
            std::cout << "DEBUG: Début shutdown GraphicsModule..." << std::endl;
            
            
            if (scene_renderer_) {
                std::cout << "DEBUG: Libération du SceneRenderer..." << std::endl;
                scene_renderer_.reset();
                std::cout << "DEBUG: SceneRenderer libéré" << std::endl;
            }
            
            if (menu_manager_) {
                menu_manager_.reset();
            }
            
            if (camera_controller_) {
                camera_controller_.reset();
            }
            
            if (ui_renderer_) {
                ui_renderer_.reset();
            }
            
            std::cout << "DEBUG: Fermeture de Raylib..." << std::endl;
            EnableCursor();
            CloseWindow();
            std::cout << "DEBUG: Raylib fermé" << std::endl;
            
            initialized_ = false;
        }
    }
    
    bool GraphicsModule::should_close() const {
        return WindowShouldClose() || menu_manager_->should_quit();
    }
    
    void GraphicsModule::begin_frame() {
        
        menu_manager_->update();
        
        
        if (!menu_manager_->is_menu_open() && !menu_manager_->is_camera_locked()) {
            camera_controller_->update();
        }
        
        BeginDrawing();
        ClearBackground(BLACK);
    }
    
    void GraphicsModule::end_frame() {
        EndDrawing();
    }
    
    void GraphicsModule::render_complete_scene() {
        
        bool is_2d_mode = menu_manager_->is_2d_mode_enabled();
        if (is_2d_mode && !camera_controller_->is_2d_mode()) {
            
            camera_controller_->switch_to_2d_view(grid_width_, grid_height_);
            scene_renderer_->set_trees_enabled(false);
            scene_renderer_->set_grass_enabled(false);
        } else if (!is_2d_mode && camera_controller_->is_2d_mode()) {
            
            camera_controller_->switch_to_3d_view();
            scene_renderer_->set_trees_enabled(menu_manager_->are_trees_enabled());
            scene_renderer_->set_grass_enabled(menu_manager_->is_grass_enabled());
        } else if (!is_2d_mode) {
            
            scene_renderer_->set_trees_enabled(menu_manager_->are_trees_enabled());
            scene_renderer_->set_grass_enabled(menu_manager_->is_grass_enabled());
        }
        
        
        scene_renderer_->set_hitboxes_enabled(menu_manager_->are_hitboxes_enabled());
        
        scene_renderer_->render_scene(camera_controller_->get_camera(), grid_width_, grid_height_, menu_manager_->is_menu_open());
        
        
        auto selected_tile = scene_renderer_->get_selected_tile();
        if (selected_tile.has_value()) {
            auto [x, y] = selected_tile.value();
            ui_renderer_->set_selected_tile(x, y);
        } else {
            ui_renderer_->clear_selected_tile();
        }
        
        
        const auto& team_names = game_state_->get_team_names();
        int player_count = static_cast<int>(game_state_->get_player_count());
        int egg_count = static_cast<int>(game_state_->get_eggs().size());
        
        ui_renderer_->render_ui(grid_width_, grid_height_, menu_manager_->is_menu_open(), 
                               menu_manager_->are_debug_infos_enabled(), camera_controller_->get_camera(), 
                               team_names, time_unit_, player_count, egg_count, game_state_,
                               menu_manager_->is_clan_display_enabled(),
                               menu_manager_->is_resources_display_enabled(),
                               menu_manager_->is_game_stats_display_enabled(),
                               menu_manager_->are_numbers_displayed());
        
        
        menu_manager_->render(game_state_);
    }

    void GraphicsModule::render_loading_message(const std::string& message) {
        BeginDrawing();
        ClearBackground(BLACK);
        ui_renderer_->render_message(message);
        EndDrawing();
    }
    
    void GraphicsModule::set_grid_size(int width, int height) {
        grid_width_ = width;
        grid_height_ = height;
    }

    void GraphicsModule::set_time_unit(int time) {
        time_unit_ = time;
    }
    
    void GraphicsModule::update_camera_for_grid() {
        camera_controller_->update_for_grid(grid_width_, grid_height_);
    }
    
    void GraphicsModule::set_game_state(interfaces::IGameState* game_state) {
        game_state_ = game_state;
        scene_renderer_->set_game_state(game_state);
    }
    
    void GraphicsModule::set_network_command_callback(NetworkCommandCallback callback) {
        network_command_callback_ = callback;
    }
    
    void GraphicsModule::set_player_inventory_request_callback(PlayerInventoryRequestCallback callback) {
        if (menu_manager_) {
            menu_manager_->set_player_inventory_request_callback(callback);
        }
    }
    
    void GraphicsModule::notify_player_death(core::PlayerId player_id) {
        if (menu_manager_) {
            menu_manager_->get_player_list_popup().mark_player_as_dead(player_id);
        }
    }
    
    void GraphicsModule::notify_player_spawn(core::PlayerId player_id) {
        if (menu_manager_) {
            menu_manager_->get_player_list_popup().mark_player_as_alive(player_id);
        }
    }
    
    void GraphicsModule::add_level_up_effect(int x, int y) {
        if (scene_renderer_) {
            scene_renderer_->add_level_up_effect(x, y);
        }
    }

    void GraphicsModule::remove_level_up_effect(int x, int y) {
        if (scene_renderer_) {
            scene_renderer_->remove_level_up_effect(x, y);
        }
    }

    void GraphicsModule::notify_game_end(const core::TeamName& winning_team) {
        std::cout << "🎉 GAME ENDED! 🎉" << std::endl;
        std::cout << "🏆 Winner: " << winning_team << " 🏆" << std::endl;
        
        
        if (ui_renderer_) {
            ui_renderer_->show_victory(winning_team);
        }
    }
    
    void GraphicsModule::add_broadcast_effect(core::PlayerId player_id, const std::string& message) {
        if (scene_renderer_) {
            scene_renderer_->add_broadcast_effect(player_id, message);
        }
    }

    void GraphicsModule::add_ejection_effect(core::PlayerId ejector_player_id) {
        if (scene_renderer_) {
            scene_renderer_->add_ejection_effect(ejector_player_id);
        }
    }
    
    void GraphicsModule::set_selected_tile(int x, int y) {
        if (scene_renderer_) {
            scene_renderer_->set_selected_tile(x, y);
        }
        if (ui_renderer_) {
            ui_renderer_->set_selected_tile(x, y);
        }
    }

    void GraphicsModule::clear_selected_tile() {
        if (scene_renderer_) {
            scene_renderer_->clear_selected_tile();
        }
        if (ui_renderer_) {
            ui_renderer_->clear_selected_tile();
        }
    }

    bool GraphicsModule::has_selected_tile() const {
        if (scene_renderer_) {
            return scene_renderer_->get_selected_tile().has_value();
        }
        return false;
    }

    std::pair<int, int> GraphicsModule::get_selected_tile() const {
        if (scene_renderer_) {
            auto selected = scene_renderer_->get_selected_tile();
            if (selected.has_value()) {
                return selected.value();
            }
        }
        return {-1, -1};
    }
} 