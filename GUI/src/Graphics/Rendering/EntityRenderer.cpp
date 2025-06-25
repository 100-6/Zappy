#include "Graphics/Rendering/EntityRenderer.hpp"
#include "Core/Types.hpp"
#include <iostream>
#include <cmath>
#include <vector>

#ifndef PI
#define PI 3.14159265358979323846f
#endif

namespace zappy::graphics {
    EntityRenderer::EntityRenderer(interfaces::IGameState* game_state, const ModelManager& model_manager)
        : game_state_(game_state), model_manager_(model_manager), trees_enabled_(true), next_team_index_(0) {
    }
    
    void EntityRenderer::render_players() {
        if (!game_state_) {
            return;
        }

        const float player_scale = 5.0f;
        const float player_height_offset = 0.1f;
        
        const auto& players = game_state_->get_all_players();
        
        for (const auto& [player_id, player] : players) {
            Vector3 player_position = {
                player.position.x * core::CELL_SIZE,
                player.position.y + player_height_offset,
                player.position.z * core::CELL_SIZE
            };

            
            
            
            float rotation_angle = 0.0f;
            const float model_base_offset = 180.0f; 
            
            switch (player.orientation) {
                case core::Direction::North:
                    rotation_angle = 0.0f + model_base_offset;      
                    break;
                case core::Direction::East:
                    rotation_angle = -90.0f + model_base_offset;    
                    break;
                case core::Direction::South:
                    rotation_angle = 180.0f + model_base_offset;    
                    break;
                case core::Direction::West:
                    rotation_angle = 90.0f + model_base_offset;     
                    break;
            }

            Color player_color = WHITE;

            if (model_manager_.is_player_model_loaded() && model_manager_.get_player_model().meshCount > 0) {
                if (model_manager_.get_player_model().meshes != nullptr) {
                    
                    Vector3 rotation_axis = {0.0f, 1.0f, 0.0f}; 
                    DrawModelEx(model_manager_.get_player_model(), player_position, rotation_axis, rotation_angle, 
                               {player_scale, player_scale, player_scale}, player_color);
                } else {
                    const float player_size = 0.4f;
                    Color fallback_color = WHITE;
                    
                    
                    DrawCube(player_position, player_size, player_size * 1.5f, player_size, fallback_color);
                    DrawCubeWires(player_position, player_size, player_size * 1.5f, player_size, BLACK);
                }
            } else {
                const float player_size = 0.4f; 
                Color fallback_color = WHITE;
                
                
                DrawCube(player_position, player_size, player_size * 1.5f, player_size, fallback_color);
                DrawCubeWires(player_position, player_size, player_size * 1.5f, player_size, BLACK);
            }
        }
    }

    void EntityRenderer::render_eggs() {
        if (!game_state_) return;
        
        const float egg_scale = 0.225f; 
        const float egg_height_offset = 0.1f; 
        Color egg_color = {255, 255, 255, 255};

        const auto& eggs = game_state_->get_eggs();
        for (const auto& egg : eggs) {
            if (model_manager_.is_egg_model_loaded()) {
                Vector3 egg_position = {
                    static_cast<float>(egg.position.x),
                    egg.position.y + egg_height_offset,
                    static_cast<float>(egg.position.z)
                };
                
                DrawModel(model_manager_.get_egg_model(), egg_position, egg_scale, egg_color);
            } else {
                const float egg_radius = 0.15f; 
                Vector3 egg_position = {
                    static_cast<float>(egg.position.x),
                    egg.position.y + egg_height_offset,
                    static_cast<float>(egg.position.z)
                };
                DrawSphere(egg_position, egg_radius, egg_color);
                DrawSphereWires(egg_position, egg_radius, 8, 8, BLACK);
            }
        }
    }
    
    void EntityRenderer::render_trees(int grid_width, int grid_height) {
        if (grid_width <= 0 || grid_height <= 0 || !trees_enabled_) return;
        
        std::vector<std::pair<int, int>> tree_positions;
        
        if (grid_width > 2 && grid_height > 2) {
            tree_positions.push_back({1, 1});
            tree_positions.push_back({grid_width - 2, 1});
            tree_positions.push_back({1, grid_height - 2});
            tree_positions.push_back({grid_width - 2, grid_height - 2});
        }
        
        if (grid_width > 6 && grid_height > 6) {
            tree_positions.push_back({grid_width / 2, 2});
            tree_positions.push_back({grid_width / 2, grid_height - 3});
            tree_positions.push_back({2, grid_height / 2});
            tree_positions.push_back({grid_width - 3, grid_height / 2});
            
            if (grid_width > 10 && grid_height > 10) {
                tree_positions.push_back({grid_width / 3, grid_height / 3});
                tree_positions.push_back({2 * grid_width / 3, grid_height / 3});
                tree_positions.push_back({grid_width / 3, 2 * grid_height / 3});
                tree_positions.push_back({2 * grid_width / 3, 2 * grid_height / 3});
            }
        }
        
        const float tree_scale = 0.13f;
        const float tree_height_offset = 0.1f;
        Color tree_color = {34, 139, 34, 255};
        
        for (const auto& pos : tree_positions) {
            Vector3 tree_position = {
                pos.first * core::CELL_SIZE,
                tree_height_offset,
                pos.second * core::CELL_SIZE
            };
            
            if (model_manager_.is_tree_model_loaded() && model_manager_.get_tree_model().meshCount > 0 && model_manager_.get_tree_model().meshes != nullptr) {
                DrawModel(model_manager_.get_tree_model(), tree_position, tree_scale, tree_color);
            } else {
                const float trunk_size = 0.1f;
                const float crown_size = 0.3f;
                
                Vector3 trunk_pos = {tree_position.x, tree_position.y + trunk_size / 2, tree_position.z};
                DrawCube(trunk_pos, trunk_size, trunk_size, trunk_size, (Color){139, 69, 19, 255});
                
                Vector3 crown_pos = {tree_position.x, tree_position.y + trunk_size + crown_size / 2, tree_position.z};
                DrawCube(crown_pos, crown_size, crown_size, crown_size, tree_color);
                DrawCubeWires(crown_pos, crown_size, crown_size, crown_size, BLACK);
            }
        }
    }
    
    void EntityRenderer::render_resources_on_tile(Vector3 position, const interfaces::TileContent& content) {
        const float resource_size = 0.15f;  
        const float height_offset = 0.08f;  
        
        for (int resource_type = 0; resource_type < 7; resource_type++) {
            int quantity = content.resources[resource_type];
            if (quantity > 0) {
                Color resource_color = get_resource_color(resource_type);
                
                int max_display = std::min(quantity, 5); 
                for (int i = 0; i < max_display; i++) {
                    Vector3 offset = get_resource_position_offset(resource_type);
                    Vector3 resource_pos = {
                        position.x + offset.x,
                        position.y + height_offset + offset.y,
                        position.z + offset.z
                    };
                    
                    if (model_manager_.is_resource_model_loaded()) {
                        auto resource_model = model_manager_.get_resource_model();
                        resource_model.materials[0].maps[MATERIAL_MAP_DIFFUSE].color = resource_color;
                        DrawModel(resource_model, resource_pos, resource_size, resource_color);
                    } else {
                        DrawCube(resource_pos, resource_size, resource_size, resource_size, resource_color);
                        DrawCubeWires(resource_pos, resource_size, resource_size, resource_size, BLACK);
                    }
                }
            }
        }
    }
    
    Color EntityRenderer::get_resource_color(int resource_type) {
        switch (resource_type) {
            case 0: return (Color){255, 215, 0, 255};   
            case 1: return (Color){128, 128, 128, 255}; 
            case 2: return (Color){139, 69, 19, 255};   
            case 3: return (Color){0, 255, 255, 255};   
            case 4: return (Color){255, 0, 255, 255};   
            case 5: return (Color){0, 0, 255, 255};     
            case 6: return (Color){255, 0, 0, 255};     
            default: return WHITE;
        }
    }
    
    Vector3 EntityRenderer::get_resource_position_offset(int resource_type) {
        float angle = (resource_type * 2.0f * PI) / 7.0f; 
        float radius = 0.25f;  
        float stack_height = 0.0f;
        
        return {
            radius * cosf(angle),
            stack_height,
            radius * sinf(angle)
        };
    }
    
    
    
    Color EntityRenderer::get_team_color(const std::string& team_name) {
        
        static const Color team_colors[] = {
            {255, 99, 71, 180},   
            {60, 179, 113, 180},  
            {255, 165, 0, 180},   
            {147, 112, 219, 180}, 
            {255, 20, 147, 180},  
            {30, 144, 255, 180},  
            {255, 215, 0, 180},   
            {0, 206, 209, 180},   
            {255, 69, 0, 180},    
            {138, 43, 226, 180}   
        };
        
        int team_index = get_team_index(team_name);
        return team_colors[team_index % 10];
    }
    
    int EntityRenderer::get_team_index(const std::string& team_name) {
        auto it = team_indices_.find(team_name);
        if (it != team_indices_.end()) {
            return it->second;
        }
        
        
        int index = next_team_index_++;
        team_indices_[team_name] = index;
        return index;
    }
    
    void EntityRenderer::render_player_auras() {
        if (!game_state_) return;
        
        const auto& players = game_state_->get_all_players();
        for (const auto& [player_id, player] : players) {
            render_player_aura(player);
        }
    }
    
    void EntityRenderer::render_player_aura(const interfaces::Player& player) {
        Vector3 player_position = {
            player.position.x * core::CELL_SIZE,
            0.05f, 
            player.position.z * core::CELL_SIZE
        };
        
        Color team_color = get_team_color(player.team);
        
        
        float time = GetTime();
        float pulse = 0.8f + 0.2f * sinf(time * 2.0f);
        
        
        float aura_radius = 0.6f * pulse;
        team_color.a = static_cast<unsigned char>(80 * pulse);
        
        
        DrawCylinderEx(player_position, {player_position.x, player_position.y + 0.02f, player_position.z}, 
                      aura_radius, aura_radius, 8, team_color);
        
        
        float outer_radius = aura_radius * 1.3f;
        team_color.a = static_cast<unsigned char>(40 * pulse);
        DrawCylinderWiresEx(player_position, {player_position.x, player_position.y + 0.02f, player_position.z}, 
                           outer_radius, outer_radius, 16, team_color);
        
        
        int num_particles = 8;
        for (int i = 0; i < num_particles; i++) {
            float angle = (i * 2.0f * PI / num_particles) + time * 1.5f;
            float particle_radius = aura_radius * 0.7f;
            
            Vector3 particle_pos = {
                player_position.x + particle_radius * cosf(angle),
                player_position.y + 0.08f + 0.03f * sinf(time * 3.0f + i),
                player_position.z + particle_radius * sinf(angle)
            };
            
            Color particle_color = team_color;
            particle_color.a = static_cast<unsigned char>(120 + 60 * sinf(time * 4.0f + i));
            DrawCube(particle_pos, 0.03f, 0.03f, 0.03f, particle_color);
        }
    }
    
    void EntityRenderer::add_broadcast_effect(core::PlayerId player_id, const std::string& message) {
        if (!game_state_) return;
        
        auto player_opt = game_state_->get_player(player_id);
        if (!player_opt.has_value()) return;
        
        const auto& player = player_opt.value();
        
        BroadcastEffect effect;
        effect.player_id = player_id;
        effect.position = {
            player.position.x * core::CELL_SIZE,
            0.1f,
            player.position.z * core::CELL_SIZE
        };
        effect.start_time = std::chrono::steady_clock::now();
        effect.duration = 3.0f; 
        effect.message = message;
        
        broadcast_effects_.push_back(effect);
    }
    
    void EntityRenderer::render_broadcast_effects() {
        cleanup_old_broadcast_effects();
        
        for (const auto& effect : broadcast_effects_) {
            render_single_broadcast_effect(effect);
        }
    }
    
    void EntityRenderer::render_single_broadcast_effect(const BroadcastEffect& effect) {
        auto current_time = std::chrono::steady_clock::now();
        float elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
            current_time - effect.start_time).count() / 1000.0f;
        
        if (elapsed >= effect.duration) return;
        
        float progress = elapsed / effect.duration;
        
        
        float max_radius = 8.0f; 
        float current_radius = progress * max_radius;
        
        
        float alpha = (1.0f - progress) * 0.8f;
        
        
        Color wave_color = {255, 255, 255, 180}; 
        if (game_state_) {
            auto player_opt = game_state_->get_player(effect.player_id);
            if (player_opt.has_value()) {
                wave_color = get_team_color(player_opt.value().team);
            }
        }
        wave_color.a = static_cast<unsigned char>(255 * alpha);
        
        
        float ring_thickness = 0.15f;
        DrawCylinderWiresEx(effect.position, 
                           {effect.position.x, effect.position.y + 0.05f, effect.position.z}, 
                           current_radius - ring_thickness, current_radius + ring_thickness, 
                           32, wave_color);
        
        
        Color inner_color = wave_color;
        inner_color.a = static_cast<unsigned char>(80 * alpha);
        DrawCylinderEx(effect.position, 
                      {effect.position.x, effect.position.y + 0.02f, effect.position.z}, 
                      current_radius * 0.8f, current_radius * 0.8f, 
                      16, inner_color);
        
        
        int num_particles = 16;
        for (int i = 0; i < num_particles; i++) {
            float angle = (i * 2.0f * PI / num_particles) + elapsed * 2.0f;
            
            Vector3 particle_pos = {
                effect.position.x + current_radius * cosf(angle),
                effect.position.y + 0.1f + 0.05f * sinf(elapsed * 4.0f + i),
                effect.position.z + current_radius * sinf(angle)
            };
            
            Color particle_color = wave_color;
            particle_color.a = static_cast<unsigned char>(150 * alpha);
            DrawCube(particle_pos, 0.08f, 0.08f, 0.08f, particle_color);
        }
    }
    
    void EntityRenderer::cleanup_old_broadcast_effects() {
        auto current_time = std::chrono::steady_clock::now();
        
        broadcast_effects_.erase(
            std::remove_if(broadcast_effects_.begin(), broadcast_effects_.end(),
                [current_time](const BroadcastEffect& effect) {
                    float elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
                        current_time - effect.start_time).count() / 1000.0f;
                    return elapsed >= effect.duration;
                }),
            broadcast_effects_.end()
        );
    }
}
