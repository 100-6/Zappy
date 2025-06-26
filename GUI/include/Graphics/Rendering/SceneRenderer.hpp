#pragma once
#include "Interfaces/IGameState.hpp"
#include "ModelManager.hpp"
#include "EntityRenderer.hpp"
#include "EffectRenderer.hpp"
#include "InputHandler.hpp"
#include <raylib.h>
#include <memory>
#include <optional>
#include <utility>

namespace zappy::graphics {
    using PlayerClickCallback = std::function<void(core::PlayerId)>;
}

namespace zappy::graphics {
    class SceneRenderer {
    public:
        SceneRenderer(interfaces::IGameState* game_state = nullptr);
        ~SceneRenderer();
        
        bool initialize();
        void render_scene(const Camera& camera, int grid_width, int grid_height, bool menu_open = false);
        void set_game_state(interfaces::IGameState* game_state);
        void set_trees_enabled(bool enabled);
        void set_hitboxes_enabled(bool enabled);
        void set_grass_enabled(bool enabled);
        void add_level_up_effect(int x, int y);
        void remove_level_up_effect(int x, int y);
        void add_broadcast_effect(core::PlayerId player_id, const std::string& message);
        void add_ejection_effect(core::PlayerId ejector_player_id);
        
        
        void handle_mouse_input(const Camera& camera, int grid_width, int grid_height, bool menu_open = false);
        std::optional<std::pair<int, int>> get_selected_tile() const;
        void set_selected_tile(int x, int y);
        void clear_selected_tile();
        
        void set_player_click_callback(PlayerClickCallback callback) {
            if (input_handler_) {
                input_handler_->set_player_click_callback(callback);
            }
        }
        
    private:
        void render_background();
        void render_grid(int grid_width, int grid_height);
        
        interfaces::IGameState* game_state_;
        bool initialized_;
        bool grass_enabled_;
        
        
        std::unique_ptr<ModelManager> model_manager_;
        std::unique_ptr<EntityRenderer> entity_renderer_;
        std::unique_ptr<EffectRenderer> effect_renderer_;
        std::unique_ptr<InputHandler> input_handler_;
    };
}