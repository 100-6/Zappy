#include "Graphics/RaylibRenderer.hpp"
#include "Graphics/GraphicsModule.hpp"
#include "Core/Types.hpp"
#include <raymath.h>
#include <iostream>

namespace zappy::graphics {
    RaylibRenderer::RaylibRenderer(interfaces::IGameState* game_state)
        : game_state_(game_state), grid_width_(0), grid_height_(0), initialized_(false) {
        
        
        graphics_module_ = std::make_unique<GraphicsModule>(game_state);
    }
    
    RaylibRenderer::~RaylibRenderer() {
        shutdown();
    }
    
    bool RaylibRenderer::initialize(int width, int height, const std::string& title) {
        initialized_ = graphics_module_->initialize(width, height, title);
        return initialized_;
    }
    
    void RaylibRenderer::shutdown() {
        if (initialized_) {
            std::cout << "DEBUG: Début shutdown RaylibRenderer..." << std::endl;
            graphics_module_->shutdown();
            graphics_module_.reset();
            std::cout << "DEBUG: RaylibRenderer fermé" << std::endl;
            initialized_ = false;
        }
    }
    
    bool RaylibRenderer::should_close() const {
        return graphics_module_->should_close();
    }
    
    void RaylibRenderer::begin_frame() {
        graphics_module_->begin_frame();
    }
    
    void RaylibRenderer::end_frame() {
        graphics_module_->end_frame();
    }
    
    void RaylibRenderer::render_scene() {
        graphics_module_->render_complete_scene();
    }

    void RaylibRenderer::render_message(const std::string& message) {
        graphics_module_->render_loading_message(message);
    }
    
    void RaylibRenderer::set_time_unit(int time) {
        graphics_module_->set_time_unit(time);
    }
    
    void RaylibRenderer::set_grid_size(int width, int height) {
        grid_width_ = width;
        grid_height_ = height;
        graphics_module_->set_grid_size(width, height);
    }
    
    void RaylibRenderer::update_camera_for_grid() {
        graphics_module_->update_camera_for_grid();
    }
    
    void RaylibRenderer::set_game_state(interfaces::IGameState* game_state) {
        game_state_ = game_state;
        graphics_module_->set_game_state(game_state);
    }
    
    void RaylibRenderer::set_network_command_callback(std::function<void(const std::string&)> callback) {
        graphics_module_->set_network_command_callback(callback);
    }
    
    void RaylibRenderer::set_player_inventory_request_callback(std::function<void(core::PlayerId)> callback) {
        graphics_module_->set_player_inventory_request_callback(callback);
    }
    
    void RaylibRenderer::notify_player_death(core::PlayerId player_id) {
        graphics_module_->notify_player_death(player_id);
    }
    
    void RaylibRenderer::notify_player_spawn(core::PlayerId player_id) {
        graphics_module_->notify_player_spawn(player_id);
    }
    
    void RaylibRenderer::add_level_up_effect(int x, int y) {
        if (graphics_module_) {
            graphics_module_->add_level_up_effect(x, y);
        }
    }
    
    void RaylibRenderer::remove_level_up_effect(int x, int y) {
        if (graphics_module_) {
            graphics_module_->remove_level_up_effect(x, y);
        }
    }
    
    void RaylibRenderer::notify_game_end(const core::TeamName& winning_team) {
        if (graphics_module_) {
            graphics_module_->notify_game_end(winning_team);
        }
    }
    
    void RaylibRenderer::add_broadcast_effect(core::PlayerId player_id, const std::string& message) {
        if (graphics_module_) {
            graphics_module_->add_broadcast_effect(player_id, message);
        }
    }
    
    void RaylibRenderer::add_ejection_effect(core::PlayerId ejector_player_id) {
        if (graphics_module_) {
            graphics_module_->add_ejection_effect(ejector_player_id);
        }
    }
}