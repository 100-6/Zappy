#include "Graphics/Rendering/SceneRenderer.hpp"
#include "Core/Types.hpp"
#include <iostream>

namespace zappy::graphics {
    SceneRenderer::SceneRenderer(interfaces::IGameState* game_state) 
        : game_state_(game_state), initialized_(false), grass_enabled_(true) {
        
        model_manager_ = std::make_unique<ModelManager>();
        entity_renderer_ = std::make_unique<EntityRenderer>(game_state, *model_manager_);
        effect_renderer_ = std::make_unique<EffectRenderer>(*model_manager_);
        input_handler_ = std::make_unique<InputHandler>();
    }
    
    SceneRenderer::~SceneRenderer() {
        std::cout << "DEBUG: SceneRenderer détruit" << std::endl;
    }
    
    bool SceneRenderer::initialize() {
        if (initialized_) return true;
        
        model_manager_->initialize();
        initialized_ = true;
        return true;
    }
    
    void SceneRenderer::render_scene(const Camera& camera, int grid_width, int grid_height, bool menu_open) {
        if (!initialized_) {
            initialize();
        }
        
        
        input_handler_->handle_mouse_input(camera, grid_width, grid_height, menu_open, game_state_);
        
        
        render_background();
        
        
        BeginMode3D(camera);
        {
            render_grid(grid_width, grid_height);
            
            
            entity_renderer_->render_player_auras();
            
            
            entity_renderer_->render_broadcast_effects();
            
            
            entity_renderer_->render_ejection_effects();
            
            effect_renderer_->render_tile_highlight(input_handler_->get_selected_tile()); 
            if (entity_renderer_->are_trees_enabled()) {
                entity_renderer_->render_trees(grid_width, grid_height);
            }
            entity_renderer_->render_players();
            entity_renderer_->render_eggs();
            effect_renderer_->update_level_up_effects();
            effect_renderer_->render_magic_rings();
        }
        EndMode3D();
    }
    
    void SceneRenderer::set_game_state(interfaces::IGameState* game_state) {
        game_state_ = game_state;
        entity_renderer_->set_game_state(game_state);
    }
    
    void SceneRenderer::set_trees_enabled(bool enabled) {
        entity_renderer_->set_trees_enabled(enabled);
    }
    
    void SceneRenderer::set_hitboxes_enabled(bool enabled) {
        entity_renderer_->set_hitboxes_enabled(enabled);
    }
    
    void SceneRenderer::set_grass_enabled(bool enabled) {
        grass_enabled_ = enabled;
        entity_renderer_->set_grass_enabled(enabled);
    }
    
    void SceneRenderer::add_level_up_effect(int x, int y) {
        effect_renderer_->add_level_up_effect(x, y);
    }
    
    void SceneRenderer::remove_level_up_effect(int x, int y) {
        effect_renderer_->remove_level_up_effect(x, y);
    }
    
    void SceneRenderer::add_broadcast_effect(core::PlayerId player_id, const std::string& message) {
        entity_renderer_->add_broadcast_effect(player_id, message);
    }
    
    void SceneRenderer::add_ejection_effect(core::PlayerId ejector_player_id) {
        entity_renderer_->add_ejection_effect(ejector_player_id);
    }
    
    void SceneRenderer::handle_mouse_input(const Camera& camera, int grid_width, int grid_height, bool menu_open) {
        input_handler_->handle_mouse_input(camera, grid_width, grid_height, menu_open, game_state_);
    }

    std::optional<std::pair<int, int>> SceneRenderer::get_selected_tile() const {
        return input_handler_->get_selected_tile();
    }

    void SceneRenderer::set_selected_tile(int x, int y) {
        input_handler_->set_selected_tile(x, y);
    }

    void SceneRenderer::clear_selected_tile() {
        input_handler_->clear_selected_tile();
    }
    
    void SceneRenderer::render_background() {
        if (model_manager_->is_background_loaded() && model_manager_->get_background_texture().id > 0) {
            int screen_width = GetScreenWidth();
            int screen_height = GetScreenHeight();
            const auto& bg_texture = model_manager_->get_background_texture();
            Rectangle source = {0, 0, (float)bg_texture.width, (float)bg_texture.height};
            Rectangle dest = {0, 0, (float)screen_width, (float)screen_height};
            Vector2 origin = {0, 0};
            DrawTexturePro(bg_texture, source, dest, origin, 0.0f, WHITE);
        }
    }
    
    void SceneRenderer::render_grid(int grid_width, int grid_height) {
        if (grid_width == 0 || grid_height == 0) {
            grid_width = 10;
            grid_height = 10;
        }
        
        for (int x = 0; x < grid_width; x++) {
            for (int z = 0; z < grid_height; z++) {
                Vector3 pos = {x * core::CELL_SIZE, 0.0f, z * core::CELL_SIZE};
                Color cell_color = ((x + z) % 2 == 0) ? (Color){34, 139, 34, 255} : (Color){0, 100, 0, 255};
                
                if (model_manager_->is_grass_model_loaded() && grass_enabled_) {
                    DrawCube(pos, core::CELL_SIZE, 0.2f, core::CELL_SIZE, cell_color);
                    
                    float grass_scale = 0.005f;
                    Vector3 grass_pos = {
                        x * core::CELL_SIZE, 
                        0.13f, 
                        z * core::CELL_SIZE
                    };
                    Color grass_color = cell_color;
                    DrawModel(model_manager_->get_grass_model(), grass_pos, grass_scale, grass_color);
                } else {
                    DrawCube(pos, core::CELL_SIZE, 0.2f, core::CELL_SIZE, cell_color);
                }
                
                DrawCubeWires(pos, core::CELL_SIZE, 0.2f, core::CELL_SIZE, BLACK);
                
                if (game_state_) {
                    const auto& tile_content = game_state_->get_tile(x, z);
                    entity_renderer_->render_resources_on_tile(pos, tile_content);
                }
            }
        }
    }
}