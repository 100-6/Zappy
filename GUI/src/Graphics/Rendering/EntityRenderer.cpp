#include "Graphics/Rendering/EntityRenderer.hpp"
#include "Graphics/UI/UIShapeUtils.hpp"
#include "Core/Types.hpp"
#include <iostream>
#include <cmath>
#include <vector>

#ifndef PI
#define PI 3.14159265358979323846f
#endif

namespace zappy::graphics {
    EntityRenderer::EntityRenderer(interfaces::IGameState* game_state, const ModelManager& model_manager)
        : game_state_(game_state), model_manager_(model_manager), trees_enabled_(true), hitboxes_enabled_(false), 
          grass_enabled_(true), next_team_index_(0) {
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
        
        int team_index = get_team_index(team_name);
        Color base_color = UIShapeUtils::ClashTheme::team_colors[team_index % 10];
        
        
        base_color.a = 120;
        return base_color;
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
        if (!game_state_ || !hitboxes_enabled_) return;
        
        const auto& players = game_state_->get_all_players();
        for (const auto& [player_id, player] : players) {
            render_player_aura(player);
        }
    }
    
    void EntityRenderer::render_player_aura(const interfaces::Player& player) {
        Vector3 player_position = {
            player.position.x * core::CELL_SIZE,
            player.position.y + 0.4f, 
            player.position.z * core::CELL_SIZE
        };
        
        
        Color team_color = get_team_color(player.team);
        team_color.a = 200; 
        
        
        float player_width = 0.6f;  
        float player_height = 1.2f; 
        float line_thickness = 0.03f;
        
        
        Vector3 corners[4] = {
            {player_position.x - player_width/2, player_position.y - player_height/2, player_position.z - player_width/2},
            {player_position.x + player_width/2, player_position.y - player_height/2, player_position.z - player_width/2},
            {player_position.x + player_width/2, player_position.y - player_height/2, player_position.z + player_width/2},
            {player_position.x - player_width/2, player_position.y - player_height/2, player_position.z + player_width/2}
        };
        
        
        for (int i = 0; i < 4; i++) {
            Vector3 bottom = corners[i];
            Vector3 top = {corners[i].x, corners[i].y + player_height, corners[i].z};
            
            
            DrawCylinderEx(bottom, top, line_thickness, line_thickness, 6, team_color);
        }
        
        
        for (int i = 0; i < 4; i++) {
            Vector3 start = {corners[i].x, corners[i].y + player_height, corners[i].z};
            Vector3 end = {corners[(i + 1) % 4].x, corners[(i + 1) % 4].y + player_height, corners[(i + 1) % 4].z};
            
            DrawCylinderEx(start, end, line_thickness, line_thickness, 6, team_color);
        }
        
        
        for (int i = 0; i < 4; i++) {
            Vector3 start = corners[i];
            Vector3 end = corners[(i + 1) % 4];
            
            DrawCylinderEx(start, end, line_thickness, line_thickness, 6, team_color);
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
        effect.duration = 2.0f; 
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
        
        
        float alpha = (1.0f - (elapsed / effect.duration));
        
        
        Color beam_color = {255, 255, 255, 255}; 
        if (game_state_) {
            auto player_opt = game_state_->get_player(effect.player_id);
            if (player_opt.has_value()) {
                beam_color = get_team_color(player_opt.value().team);
            }
        }
        
        
        Vector3 start_pos = {
            effect.position.x,
            effect.position.y + 0.7f, 
            effect.position.z
        };
        
        
        Vector3 end_pos = {
            effect.position.x,
            effect.position.y + 12.0f, 
            effect.position.z
        };
        
        
        float pulse = 1.0f + 0.2f * sinf(elapsed * 6.0f);
        
        
        beam_color.a = static_cast<unsigned char>(200 * alpha * pulse);
        DrawCylinderEx(start_pos, end_pos, 0.08f, 0.04f, 8, beam_color);
        
        
        Color glow_color = beam_color;
        glow_color.a = static_cast<unsigned char>(60 * alpha);
        DrawCylinderEx(start_pos, end_pos, 0.15f, 0.08f, 8, glow_color);
        
        
        Color base_glow = beam_color;
        base_glow.a = static_cast<unsigned char>(150 * alpha * pulse);
        DrawSphere(start_pos, 0.12f * pulse, base_glow);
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
    
    void EntityRenderer::add_ejection_effect(core::PlayerId ejector_player_id) {
        if (!game_state_) return;
        
        auto player_opt = game_state_->get_player(ejector_player_id);
        if (!player_opt.has_value()) return;
        
        const auto& player = player_opt.value();
        
        EjectionEffect effect;
        effect.ejector_player_id = ejector_player_id;
        effect.position = {
            player.position.x * core::CELL_SIZE,
            0.1f,
            player.position.z * core::CELL_SIZE
        };
        effect.start_time = std::chrono::steady_clock::now();
        effect.duration = 1.5f; 
        
        ejection_effects_.push_back(effect);
    }
    
    void EntityRenderer::render_ejection_effects() {
        cleanup_old_ejection_effects();
        
        for (const auto& effect : ejection_effects_) {
            render_single_ejection_effect(effect);
        }
    }
    
    void EntityRenderer::render_single_ejection_effect(const EjectionEffect& effect) {
        auto current_time = std::chrono::steady_clock::now();
        float elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
            current_time - effect.start_time).count() / 1000.0f;
        
        if (elapsed >= effect.duration) return;
        
        
        float alpha = (1.0f - (elapsed / effect.duration));
        
        
        Color shock_color = {255, 100, 0, 255}; 
        if (game_state_) {
            auto player_opt = game_state_->get_player(effect.ejector_player_id);
            if (player_opt.has_value()) {
                
                Color team_color = get_team_color(player_opt.value().team);
                shock_color.r = (team_color.r + 255) / 2;
                shock_color.g = (team_color.g + 100) / 2;
                shock_color.b = (team_color.b + 0) / 2;
            }
        }
        
        
        Vector3 center_pos = {
            effect.position.x,
            effect.position.y + 0.5f,
            effect.position.z
        };
        
        
        float shock_radius = elapsed * 2.0f; 
        float pulse = 1.0f + 0.5f * sinf(elapsed * 10.0f); 
        
        
        shock_color.a = static_cast<unsigned char>(180 * alpha);
        DrawCircle3D(center_pos, shock_radius, {1, 0, 0}, 90.0f, shock_color);
        
        
        for (int i = 0; i < 8; i++) {
            float angle = (i * 2.0f * PI) / 8.0f;
            float particle_distance = elapsed * 1.5f;
            
            Vector3 particle_pos = {
                center_pos.x + cosf(angle) * particle_distance,
                center_pos.y + 0.3f,
                center_pos.z + sinf(angle) * particle_distance
            };
            
            Color particle_color = shock_color;
            particle_color.a = static_cast<unsigned char>(200 * alpha * pulse);
            DrawSphere(particle_pos, 0.05f * pulse, particle_color);
        }
        
        
        Color center_glow = shock_color;
        center_glow.a = static_cast<unsigned char>(220 * alpha * pulse);
        DrawSphere(center_pos, 0.2f * pulse, center_glow);
        
        
        Vector3 lightning_top = {
            center_pos.x,
            center_pos.y + 1.0f * alpha,
            center_pos.z
        };
        
        Color lightning_color = {255, 255, 200, static_cast<unsigned char>(150 * alpha)};
        DrawCylinderEx(center_pos, lightning_top, 0.02f, 0.01f, 6, lightning_color);
    }
    
    void EntityRenderer::cleanup_old_ejection_effects() {
        auto current_time = std::chrono::steady_clock::now();
        
        ejection_effects_.erase(
            std::remove_if(ejection_effects_.begin(), ejection_effects_.end(),
                [current_time](const EjectionEffect& effect) {
                    float elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
                        current_time - effect.start_time).count() / 1000.0f;
                    return elapsed >= effect.duration;
                }),
            ejection_effects_.end()
        );
    }
}
