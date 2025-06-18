#pragma once
#include "Interfaces/IGameState.hpp"
#include <raylib.h>

namespace zappy::graphics {
    class SceneRenderer {
    public:
        SceneRenderer(interfaces::IGameState* game_state = nullptr);
        ~SceneRenderer();
        
        bool initialize();
        void render_scene(const Camera& camera, int grid_width, int grid_height);
        void set_game_state(interfaces::IGameState* game_state);
        
    private:
        void load_background_texture();
        void render_background();
        void render_grid(int grid_width, int grid_height);
        void render_players();
        
        interfaces::IGameState* game_state_;
        Texture2D background_texture_;
        bool background_loaded_;
        bool initialized_;
    };
} 