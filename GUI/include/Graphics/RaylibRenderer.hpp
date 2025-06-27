#pragma once
#include "Interfaces/IRenderer.hpp"
#include "Interfaces/IGameState.hpp"
#include <memory>
#include <string>

namespace zappy::graphics {
    class GraphicsModule;
    
    class RaylibRenderer : public interfaces::IRenderer {
    public:
        explicit RaylibRenderer(interfaces::IGameState* game_state);
        ~RaylibRenderer() override;
        
        bool initialize(int width, int height, const std::string& title) override;
        void shutdown() override;
        
        bool should_close() const override;
        
        void begin_frame() override;
        void end_frame() override;
        void render_scene() override;
        void render_message(const std::string& message) override;
        
        void set_time_unit(int time) override;
        void set_grid_size(int width, int height) override;
        void update_camera_for_grid() override;
        void set_game_state(interfaces::IGameState* game_state) override;
        
        void notify_player_death(core::PlayerId player_id) override;
        void notify_player_spawn(core::PlayerId player_id) override;
        void add_level_up_effect(int x, int y) override;
        void remove_level_up_effect(int x, int y) override;
        void notify_game_end(const core::TeamName& winning_team) override;
        
        void add_broadcast_effect(core::PlayerId player_id, const std::string& message);
        void add_ejection_effect(core::PlayerId ejector_player_id);
        
        void set_network_command_callback(std::function<void(const std::string&)> callback);
        void set_player_inventory_request_callback(std::function<void(core::PlayerId)> callback);
        
    private:
        
        std::unique_ptr<GraphicsModule> graphics_module_;
        
        
        interfaces::IGameState* game_state_;
        int grid_width_;
        int grid_height_;
        bool initialized_;
        
        
        bool escape_menu_open_;
        bool quit_game_requested_;
        bool escape_key_pressed_last_frame_;
    };
}