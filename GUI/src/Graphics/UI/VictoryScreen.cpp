#include "Graphics/UI/VictoryScreen.hpp"
#include <cmath>
#include <random>
#include <algorithm>

#ifndef PI
#define PI 3.14159265358979323846f
#endif

namespace zappy::graphics {
    VictoryScreen::VictoryScreen() 
        : visible_(false), title_scale_(1.0f), title_rotation_(0.0f),
          background_overlay_{0, 0, 0, 0} {
        
        // Reserve space for particles
        confetti_.reserve(MAX_CONFETTI);
        fireworks_.reserve(MAX_FIREWORKS);
    }
    
    void VictoryScreen::show_victory(const std::string& winning_team) {
        visible_ = true;
        winning_team_ = winning_team;
        start_time_ = std::chrono::steady_clock::now();
        
        // Reset animations
        title_scale_ = 0.1f;
        title_rotation_ = 0.0f;
        background_overlay_ = {0, 0, 0, 0};
        
        // Clear particles
        confetti_.clear();
        fireworks_.clear();
    }
    
    void VictoryScreen::hide_victory() {
        visible_ = false;
        confetti_.clear();
        fireworks_.clear();
    }
    
    void VictoryScreen::render() {
        if (!visible_) return;
        
        update_animations();
        
        render_background();
        render_fireworks();
        render_confetti();
        render_title();
        render_winning_team();
    }
    
    void VictoryScreen::update_animations() {
        auto current_time = std::chrono::steady_clock::now();
        float elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
            current_time - start_time_).count() / 1000.0f;
        
        // Animate title scale (bounce effect)
        if (elapsed < 2.0f) {
            float progress = elapsed / 2.0f;
            title_scale_ = 0.1f + 1.2f * (1.0f - powf(1.0f - progress, 3.0f));
            if (title_scale_ > 1.0f) {
                title_scale_ = 1.0f + 0.3f * sinf((elapsed - 1.0f) * 8.0f * PI) * expf(-(elapsed - 1.0f) * 3.0f);
            }
        } else {
            title_scale_ = 1.0f + 0.05f * sinf(elapsed * 2.0f);
        }
        
        // Animate title rotation
        title_rotation_ = 2.0f * sinf(elapsed * 0.8f);
        
        // Animate background overlay
        float alpha_progress = std::min(elapsed / 1.0f, 1.0f);
        background_overlay_.a = (unsigned char)(120 * alpha_progress);
        
        // Spawn confetti
        static float last_confetti_spawn = 0.0f;
        if (elapsed - last_confetti_spawn > 1.0f / CONFETTI_SPAWN_RATE && confetti_.size() < MAX_CONFETTI) {
            spawn_confetti();
            last_confetti_spawn = elapsed;
        }
        
        // Spawn fireworks
        static float last_firework_spawn = 0.0f;
        if (elapsed - last_firework_spawn > 1.0f / FIREWORK_SPAWN_RATE && fireworks_.size() < MAX_FIREWORKS) {
            spawn_firework();
            last_firework_spawn = elapsed;
        }
        
        // Update confetti
        for (auto& particle : confetti_) {
            particle.position.x += particle.velocity.x * GetFrameTime();
            particle.position.y += particle.velocity.y * GetFrameTime();
            particle.velocity.y += 300.0f * GetFrameTime(); // Gravity
            particle.rotation += particle.rotation_speed * GetFrameTime();
        }
        
        // Remove confetti that fell off screen
        confetti_.erase(
            std::remove_if(confetti_.begin(), confetti_.end(),
                [](const ConfettiParticle& p) {
                    return p.position.y > GetScreenHeight() + 100;
                }),
            confetti_.end()
        );
        
        // Update fireworks
        for (auto& firework : fireworks_) {
            firework.life_time += GetFrameTime();
            for (size_t i = 0; i < firework.particles.size(); ++i) {
                firework.particles[i].x += firework.velocities[i].x * GetFrameTime();
                firework.particles[i].y += firework.velocities[i].y * GetFrameTime();
                firework.velocities[i].y += 200.0f * GetFrameTime(); // Gravity
            }
        }
        
        // Remove expired fireworks
        fireworks_.erase(
            std::remove_if(fireworks_.begin(), fireworks_.end(),
                [](const Firework& f) {
                    return f.life_time > f.max_life_time;
                }),
            fireworks_.end()
        );
    }
    
    void VictoryScreen::render_background() {
        // Semi-transparent overlay
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), background_overlay_);
        
        // Animated gradient background
        auto current_time = std::chrono::steady_clock::now();
        float elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
            current_time - start_time_).count() / 1000.0f;
        
        float wave1 = sinf(elapsed * 2.0f) * 0.5f + 0.5f;
        float wave2 = cosf(elapsed * 1.5f) * 0.5f + 0.5f;
        
        Color color1 = {
            (unsigned char)(50 + 50 * wave1),
            (unsigned char)(20 + 30 * wave2),
            (unsigned char)(100 + 50 * wave1),
            80
        };
        
        Color color2 = {
            (unsigned char)(100 + 50 * wave2),
            (unsigned char)(50 + 30 * wave1),
            (unsigned char)(150 + 50 * wave2),
            80
        };
        
        // Draw gradient rectangles
        for (int i = 0; i < GetScreenHeight(); i += 20) {
            float t = (float)i / GetScreenHeight();
            Color blend = {
                (unsigned char)(color1.r * (1.0f - t) + color2.r * t),
                (unsigned char)(color1.g * (1.0f - t) + color2.g * t),
                (unsigned char)(color1.b * (1.0f - t) + color2.b * t),
                (unsigned char)(color1.a * (1.0f - t) + color2.a * t)
            };
            DrawRectangle(0, i, GetScreenWidth(), 20, blend);
        }
    }
    
    void VictoryScreen::render_title() {
        const char* title_text = "🎉 VICTORY! 🎉";
        int font_size = 80;
        Vector2 text_size = MeasureTextEx(GetFontDefault(), title_text, font_size * title_scale_, 1.0f);
        
        Vector2 position = {
            (GetScreenWidth() - text_size.x) / 2.0f,
            GetScreenHeight() / 4.0f
        };
        
        // Draw title with glow effect
        for (int i = 0; i < 5; i++) {
            float offset = (5 - i) * 3.0f;
            Color glow_color = {255, 215, 0, (unsigned char)(100 - i * 20)};
            
            DrawTextPro(GetFontDefault(), title_text, 
                       {position.x + offset, position.y + offset}, 
                       {text_size.x / 2, text_size.y / 2}, 
                       title_rotation_, font_size * title_scale_, 1.0f, glow_color);
        }
        
        // Main title
        Color main_color = {255, 255, 255, 255};
        DrawTextPro(GetFontDefault(), title_text, position, 
                   {text_size.x / 2, text_size.y / 2}, 
                   title_rotation_, font_size * title_scale_, 1.0f, main_color);
    }
    
    void VictoryScreen::render_winning_team() {
        std::string team_text = "🏆 " + winning_team_ + " WINS! 🏆";
        int font_size = 50;
        Vector2 text_size = MeasureTextEx(GetFontDefault(), team_text.c_str(), font_size, 1.0f);
        
        Vector2 position = {
            (GetScreenWidth() - text_size.x) / 2.0f,
            GetScreenHeight() / 2.0f
        };
        
        // Pulsing effect
        auto current_time = std::chrono::steady_clock::now();
        float elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
            current_time - start_time_).count() / 1000.0f;
        
        float pulse = 1.0f + 0.2f * sinf(elapsed * 4.0f);
        
        // Shadow
        DrawTextEx(GetFontDefault(), team_text.c_str(), 
                  {position.x + 3, position.y + 3}, 
                  font_size * pulse, 1.0f, {0, 0, 0, 150});
        
        // Main text with rainbow effect
        Color rainbow_colors[] = {
            {255, 0, 0, 255},    // Red
            {255, 127, 0, 255},  // Orange
            {255, 255, 0, 255},  // Yellow
            {0, 255, 0, 255},    // Green
            {0, 0, 255, 255},    // Blue
            {75, 0, 130, 255},   // Indigo
            {148, 0, 211, 255}   // Violet
        };
        
        for (size_t i = 0; i < team_text.length(); ++i) {
            Color color = rainbow_colors[(int)(elapsed * 2.0f + i) % 7];
            char single_char[2] = {team_text[i], '\0'};
            Vector2 char_pos = {
                position.x + i * (font_size * 0.6f * pulse),
                position.y + sinf(elapsed * 3.0f + i * 0.3f) * 10.0f
            };
            DrawTextEx(GetFontDefault(), single_char, char_pos, font_size * pulse, 1.0f, color);
        }
    }
    
    void VictoryScreen::render_confetti() {
        for (const auto& particle : confetti_) {
            Vector2 points[4] = {
                {particle.position.x - particle.size, particle.position.y - particle.size},
                {particle.position.x + particle.size, particle.position.y - particle.size},
                {particle.position.x + particle.size, particle.position.y + particle.size},
                {particle.position.x - particle.size, particle.position.y + particle.size}
            };
            
            // Rotate points
            float cos_rot = cosf(particle.rotation);
            float sin_rot = sinf(particle.rotation);
            
            for (int i = 0; i < 4; ++i) {
                float x = points[i].x - particle.position.x;
                float y = points[i].y - particle.position.y;
                points[i].x = particle.position.x + x * cos_rot - y * sin_rot;
                points[i].y = particle.position.y + x * sin_rot + y * cos_rot;
            }
            
            // Draw confetti piece
            DrawTriangle(points[0], points[1], points[2], particle.color);
            DrawTriangle(points[0], points[2], points[3], particle.color);
        }
    }
    
    void VictoryScreen::render_fireworks() {
        for (const auto& firework : fireworks_) {
            float alpha = 1.0f - (firework.life_time / firework.max_life_time);
            
            for (size_t i = 0; i < firework.particles.size(); ++i) {
                Color color = firework.colors[i];
                color.a = (unsigned char)(color.a * alpha);
                
                DrawCircleV(firework.particles[i], 3.0f, color);
                
                // Trail effect
                if (i > 0) {
                    color.a = (unsigned char)(color.a * 0.5f);
                    DrawLineV(firework.particles[i], 
                             {firework.particles[i].x - firework.velocities[i].x * 0.1f,
                              firework.particles[i].y - firework.velocities[i].y * 0.1f}, 
                             color);
                }
            }
        }
    }
    
    void VictoryScreen::spawn_confetti() {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_real_distribution<float> x_dist(0, GetScreenWidth());
        std::uniform_real_distribution<float> vel_x_dist(-200, 200);
        std::uniform_real_distribution<float> vel_y_dist(-500, -200);
        std::uniform_real_distribution<float> rot_speed_dist(-720, 720);
        std::uniform_real_distribution<float> size_dist(3, 8);
        
        Color colors[] = {
            {255, 0, 0, 255}, {0, 255, 0, 255}, {0, 0, 255, 255},
            {255, 255, 0, 255}, {255, 0, 255, 255}, {0, 255, 255, 255},
            {255, 165, 0, 255}, {255, 192, 203, 255}
        };
        
        for (int i = 0; i < 5; ++i) {
            ConfettiParticle particle;
            particle.position = {x_dist(gen), -10.0f};
            particle.velocity = {vel_x_dist(gen), vel_y_dist(gen)};
            particle.color = colors[gen() % 8];
            particle.rotation = 0.0f;
            particle.rotation_speed = rot_speed_dist(gen);
            particle.size = size_dist(gen);
            
            confetti_.push_back(particle);
        }
    }
    
    void VictoryScreen::spawn_firework() {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_real_distribution<float> x_dist(GetScreenWidth() * 0.2f, GetScreenWidth() * 0.8f);
        std::uniform_real_distribution<float> y_dist(GetScreenHeight() * 0.3f, GetScreenHeight() * 0.7f);
        
        Firework firework;
        firework.position = {x_dist(gen), y_dist(gen)};
        firework.life_time = 0.0f;
        firework.max_life_time = 3.0f;
        
        // Create particles in a circle
        int particle_count = 20;
        for (int i = 0; i < particle_count; ++i) {
            float angle = (2.0f * PI * i) / particle_count;
            float speed = 100.0f + (gen() % 100);
            
            firework.particles.push_back(firework.position);
            firework.velocities.push_back({
                cosf(angle) * speed,
                sinf(angle) * speed
            });
            
            Color colors[] = {
                {255, 100, 100, 255}, {100, 255, 100, 255}, {100, 100, 255, 255},
                {255, 255, 100, 255}, {255, 100, 255, 255}, {100, 255, 255, 255},
                {255, 200, 100, 255}, {200, 100, 255, 255}
            };
            firework.colors.push_back(colors[gen() % 8]);
        }
        
        fireworks_.push_back(firework);
    }
}
