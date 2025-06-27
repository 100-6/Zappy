#pragma once
#include "Interfaces/IGameState.hpp"
#include "Graphics/Rendering/ModelManager.hpp"
#include "Core/Types.hpp"
#include <raylib.h>
#include <unordered_map>
#include <chrono>

namespace zappy::graphics {
    struct BroadcastEffect {
        core::PlayerId player_id;
        Vector3 position;
        std::chrono::steady_clock::time_point start_time;
        float duration;
        std::string message;
    };
    
    struct EjectionEffect {
        core::PlayerId ejector_player_id;
        Vector3 position;
        std::chrono::steady_clock::time_point start_time;
        float duration;
    };
    
    class EntityRenderer {
    public:
        EntityRenderer(interfaces::IGameState* game_state, const ModelManager& model_manager);
        ~EntityRenderer() = default;

        void render_players();
        void render_eggs();
        void render_trees(int grid_width, int grid_height);
        void render_resources_on_tile(Vector3 position, const interfaces::TileContent& content);
        
        
        void render_player_auras();
        void render_broadcast_effects();
        void render_ejection_effects();
        void add_broadcast_effect(core::PlayerId player_id, const std::string& message);
        void add_ejection_effect(core::PlayerId ejector_player_id);
        void cleanup_old_broadcast_effects();
        void cleanup_old_ejection_effects();
        
        void set_game_state(interfaces::IGameState* game_state) { game_state_ = game_state; }
        void set_trees_enabled(bool enabled) { trees_enabled_ = enabled; }
        bool are_trees_enabled() const { return trees_enabled_; }
        
        void set_hitboxes_enabled(bool enabled) { hitboxes_enabled_ = enabled; }
        bool are_hitboxes_enabled() const { return hitboxes_enabled_; }
        
        void set_grass_enabled(bool enabled) { grass_enabled_ = enabled; }
        bool is_grass_enabled() const { return grass_enabled_; }

    private:
        Color get_resource_color(int resource_type);
        Vector3 get_resource_position_offset(int resource_type);
        
        
        Color get_team_color(const std::string& team_name);
        int get_team_index(const std::string& team_name);
        void render_player_aura(const interfaces::Player& player);
        void render_single_broadcast_effect(const BroadcastEffect& effect);
        void render_single_ejection_effect(const EjectionEffect& effect);

        interfaces::IGameState* game_state_;
        const ModelManager& model_manager_;
        bool trees_enabled_;
        bool hitboxes_enabled_;
        bool grass_enabled_;
        
        
        std::unordered_map<std::string, int> team_indices_;
        int next_team_index_;
        
        
        std::vector<BroadcastEffect> broadcast_effects_;
        std::vector<EjectionEffect> ejection_effects_;
    };
}
