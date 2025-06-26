#include "Graphics/Rendering/EffectRenderer.hpp"
#include "Core/Types.hpp"
#include <cmath>
#include <algorithm>

#ifndef PI
#define PI 3.14159265358979323846f
#endif

namespace zappy::graphics {
    EffectRenderer::EffectRenderer(const ModelManager& model_manager)
        : model_manager_(model_manager) {
    }
    
    void EffectRenderer::add_level_up_effect(int x, int y) {
        LevelUpEffect effect;
        effect.x = x;
        effect.y = y;
        effect.start_time = std::chrono::steady_clock::now();
        effect.duration = 5.0f; // Reduced to 5 seconds
        level_up_effects_.push_back(effect);
    }
    
    void EffectRenderer::remove_level_up_effect(int x, int y) {
        level_up_effects_.erase(
            std::remove_if(level_up_effects_.begin(), level_up_effects_.end(),
                [x, y](const LevelUpEffect& effect) {
                    return effect.x == x && effect.y == y;
                }),
            level_up_effects_.end()
        );
    }
    
    void EffectRenderer::update_level_up_effects() {
        auto current_time = std::chrono::steady_clock::now();
        
        level_up_effects_.erase(
            std::remove_if(level_up_effects_.begin(), level_up_effects_.end(),
                [current_time](const LevelUpEffect& effect) {
                    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
                        current_time - effect.start_time).count() / 1000.0f;
                    return elapsed >= effect.duration;
                }),
            level_up_effects_.end()
        );
    }
    
    void EffectRenderer::render_magic_rings() {
        if (level_up_effects_.empty()) return;
        
        auto current_time = std::chrono::steady_clock::now();
        const float ring_scale = 0.3f; // Smaller, more realistic size
        const float ring_height_offset = 0.4f; // Moderate elevation  
        
        for (const auto& effect : level_up_effects_) {
            auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
                current_time - effect.start_time).count() / 1000.0f;
            
            float animation_progress = elapsed / effect.duration; 
            float rotation_speed = 25.0f; 
            float rotation_angle = elapsed * rotation_speed;
            
            float pulse_scale = 1.0f + 0.15f * sinf(elapsed * 1.5f * PI); 
            float final_scale = ring_scale * pulse_scale;
            
            float alpha = 1.0f;
            if (animation_progress > 0.7f) {
                alpha = 1.0f - ((animation_progress - 0.7f) / 0.3f);
            }
            
            Vector3 ring_position = {
                effect.x * core::CELL_SIZE,
                ring_height_offset,
                effect.y * core::CELL_SIZE
            };
            
            Color ring_color = {255, 255, 255, (unsigned char)(255 * alpha)}; 
            
            if (model_manager_.is_magic_ring_model_loaded() && model_manager_.get_magic_ring_model().meshCount > 0) {
                DrawModelEx(model_manager_.get_magic_ring_model(), ring_position, {0, 1, 0}, rotation_angle, 
                           {final_scale, final_scale, final_scale}, ring_color);
            } else {
                Color fallback_color = {255, 215, 0, (unsigned char)(255 * alpha)}; 
                
                // Simple ring
                DrawCylinder(ring_position, 0.06f * final_scale, 0.08f * final_scale, 0.016f, 16, fallback_color);
                DrawCylinderWires(ring_position, 0.06f * final_scale, 0.08f * final_scale, 0.016f, 16, WHITE);
                
                // Floating particles around the ring
                for (int i = 0; i < 8; i++) {
                    float particle_angle = (i * 2.0f * PI / 8.0f) + rotation_angle * PI / 180.0f;
                    Vector3 particle_pos = {
                        ring_position.x + 0.1f * final_scale * cosf(particle_angle),
                        ring_position.y + 0.1f + 0.05f * sinf(elapsed * 3.0f + i), 
                        ring_position.z + 0.1f * final_scale * sinf(particle_angle)
                    };
                    DrawCube(particle_pos, 0.04f, 0.04f, 0.04f, fallback_color);
                }
            }
        }
    }

    void EffectRenderer::render_tile_highlight(const std::optional<std::pair<int, int>>& selected_tile) {
        if (!selected_tile.has_value()) return;
        
        auto [x, y] = selected_tile.value();
        Vector3 pos = {x * core::CELL_SIZE, 0.02f, y * core::CELL_SIZE};
        
        float time = GetTime();
        
        float pulse = (sinf(time * 2.5f) + 1.0f) * 0.5f; 
        float alpha = 0.8f + pulse * 0.2f; 
        
        Color highlight_color = {255, 255, 0, static_cast<unsigned char>(alpha * 255)}; 
        
        DrawCube(pos, core::CELL_SIZE, 0.12f, core::CELL_SIZE, highlight_color);
        
        Vector3 second_pos = {pos.x, pos.y + 0.06f, pos.z};
        Color second_color = {255, 215, 0, static_cast<unsigned char>(alpha * 180)}; 
        DrawCube(second_pos, core::CELL_SIZE * 0.9f, 0.04f, core::CELL_SIZE * 0.9f, second_color);
        
        Color border_bright = {255, 255, 255, 255}; 
        Color border_medium = {255, 215, 0, 255};   
        Color border_dark = {255, 140, 0, 255};     
        
        DrawCubeWires(pos, core::CELL_SIZE, 0.12f, core::CELL_SIZE, border_bright);
        
        Vector3 mid_pos = {pos.x, pos.y + 0.02f, pos.z};
        DrawCubeWires(mid_pos, core::CELL_SIZE + 0.02f, 0.08f, core::CELL_SIZE + 0.02f, border_medium);
        
        Vector3 outer_pos = {pos.x, pos.y + 0.04f, pos.z};
        DrawCubeWires(outer_pos, core::CELL_SIZE + 0.08f, 0.04f, core::CELL_SIZE + 0.08f, border_dark);
        
        float corner_height = 1.2f; 
        float height_pulse = 0.2f + 0.3f * sinf(time * 3.0f); 
        
        Vector3 corners[4] = {
            {pos.x - core::CELL_SIZE/2, pos.y, pos.z - core::CELL_SIZE/2},
            {pos.x + core::CELL_SIZE/2, pos.y, pos.z - core::CELL_SIZE/2},
            {pos.x - core::CELL_SIZE/2, pos.y, pos.z + core::CELL_SIZE/2},
            {pos.x + core::CELL_SIZE/2, pos.y, pos.z + core::CELL_SIZE/2}
        };
        
        for (int i = 0; i < 4; i++) {
            Vector3 start = corners[i];
            Vector3 end = {start.x, start.y + corner_height + height_pulse, start.z};
            
            DrawLine3D(start, end, border_bright);
            
            Vector3 start2 = {start.x + 0.03f, start.y, start.z};
            Vector3 end2 = {end.x + 0.03f, end.y, end.z};
            DrawLine3D(start2, end2, border_medium);
            
            Vector3 start3 = {start.x, start.y, start.z + 0.03f};
            Vector3 end3 = {end.x, end.y, end.z + 0.03f};
            DrawLine3D(start3, end3, border_dark);
        }
        
        int num_particles = 12; 
        float rotation_speed = time * 1.5f;
        float particle_radius = core::CELL_SIZE * 0.45f;
        
        for (int i = 0; i < num_particles; i++) {
            float angle = (i * 2.0f * PI / num_particles) + rotation_speed;
            float particle_height = 0.4f + 0.3f * sinf(time * 2.5f + i);
            
            Vector3 particle_pos = {
                pos.x + particle_radius * cosf(angle),
                particle_height,
                pos.z + particle_radius * sinf(angle)
            };
            
            Color particle_color = {255, 255, 255, static_cast<unsigned char>(200 + 55 * sinf(time * 4.0f + i))};
            DrawCube(particle_pos, 0.05f, 0.05f, 0.05f, particle_color);
            
            Color particle_halo = {255, 255, 100, static_cast<unsigned char>(100 + 50 * sinf(time * 4.0f + i))};
            DrawCube(particle_pos, 0.08f, 0.08f, 0.08f, particle_halo);
        }
        
        float halo_size1 = core::CELL_SIZE * 1.5f;
        float halo_alpha1 = 0.3f + 0.2f * sinf(time * 2.0f);
        Color halo_color1 = {255, 255, 150, static_cast<unsigned char>(halo_alpha1 * 150)};
        
        Vector3 halo_pos1 = {pos.x, 0.003f, pos.z};
        DrawCube(halo_pos1, halo_size1, 0.015f, halo_size1, halo_color1);
        
        float halo_size2 = core::CELL_SIZE * 1.1f;
        float halo_alpha2 = 0.5f + 0.4f * sinf(time * 3.0f);
        Color halo_color2 = {255, 255, 0, static_cast<unsigned char>(halo_alpha2 * 200)};
        
        Vector3 halo_pos2 = {pos.x, 0.007f, pos.z};
        DrawCube(halo_pos2, halo_size2, 0.02f, halo_size2, halo_color2);
    }
}
