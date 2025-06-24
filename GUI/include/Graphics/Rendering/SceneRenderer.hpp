#pragma once
#include "Interfaces/IGameState.hpp"
#include <raylib.h>
#include <unordered_map>
#include <chrono>

namespace zappy::graphics {
    class SceneRenderer {
    public:
        SceneRenderer(interfaces::IGameState* game_state = nullptr);
        ~SceneRenderer();
        
        bool initialize();
        void render_scene(const Camera& camera, int grid_width, int grid_height);
        void set_game_state(interfaces::IGameState* game_state);
        void set_trees_enabled(bool enabled) { trees_enabled_ = enabled; }
        void add_level_up_effect(int x, int y);
        void remove_level_up_effect(int x, int y);
        
    private:
        void load_background_texture();
        void load_resource_model();
        void load_egg_model();
        void load_player_model();
        void load_grass_model();
        void load_tree_model();
        void load_magic_ring_model();
        void render_background();
        void render_grid(int grid_width, int grid_height);
        void render_players();
        void render_eggs();
        void render_trees(int grid_width, int grid_height);
        void render_magic_rings();
        void render_resources_on_tile(Vector3 position, const interfaces::TileContent& content);
        Color get_resource_color(int resource_type);
        Vector3 get_resource_position_offset(int resource_type);
        void update_level_up_effects();
        
        interfaces::IGameState* game_state_;
        Texture2D background_texture_;
        bool background_loaded_;
        bool initialized_;
        
        Model resource_model_;
        bool model_loaded_;
        Model egg_model_;
        bool egg_model_loaded_;
        Model player_model_;
        bool player_model_loaded_;
        Model grass_model_;
        bool grass_model_loaded_;
        Model tree_model_;
        bool tree_model_loaded_;
        Model magic_ring_model_;
        bool magic_ring_model_loaded_;
        
        bool trees_enabled_;
        
        struct LevelUpEffect {
            int x, y;
            std::chrono::steady_clock::time_point start_time;
            float duration;
        };
        std::vector<LevelUpEffect> level_up_effects_;
    };
}