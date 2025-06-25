#pragma once
#include <raylib.h>
#include <string>
#include <chrono>
#include <vector>

namespace zappy::graphics {
    class VictoryScreen {
    public:
        VictoryScreen();
        ~VictoryScreen() = default;
        
        void show_victory(const std::string& winning_team);
        void hide_victory();
        void render();
        
        bool is_visible() const { return visible_; }
        
    private:
        void render_background();
        void render_title();
        void render_winning_team();
        void render_confetti();
        void render_fireworks();
        void update_animations();
        void spawn_confetti();
        void spawn_firework();
        
        struct ConfettiParticle {
            Vector2 position;
            Vector2 velocity;
            Color color;
            float rotation;
            float rotation_speed;
            float size;
        };
        
        struct Firework {
            Vector2 position;
            std::vector<Vector2> particles;
            std::vector<Vector2> velocities;
            std::vector<Color> colors;
            float life_time;
            float max_life_time;
        };
        
        bool visible_;
        std::string winning_team_;
        std::chrono::steady_clock::time_point start_time_;
        
        // Animation properties
        float title_scale_;
        float title_rotation_;
        Color background_overlay_;
        
        // Particle effects
        std::vector<ConfettiParticle> confetti_;
        std::vector<Firework> fireworks_;
        
        // Constants
        static constexpr int MAX_CONFETTI = 200;
        static constexpr int MAX_FIREWORKS = 5;
        static constexpr float CONFETTI_SPAWN_RATE = 10.0f;
        static constexpr float FIREWORK_SPAWN_RATE = 0.5f;
    };
}
