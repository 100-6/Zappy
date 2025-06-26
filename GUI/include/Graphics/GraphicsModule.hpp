#pragma once


#include "Graphics/Rendering/SceneRenderer.hpp"
#include "Graphics/UI/UIRenderer.hpp"
#include "Graphics/Input/MenuManager.hpp"
#include "Graphics/Input/CameraController.hpp"
#include "Interfaces/IGameState.hpp"
#include <memory>
#include <raylib.h>
#include <functional>

namespace zappy::graphics {
    using NetworkCommandCallback = std::function<void(const std::string&)>;
    using PlayerDeathCallback = std::function<void(core::PlayerId)>;
    using PlayerInventoryRequestCallback = std::function<void(core::PlayerId)>;
    
    class GraphicsModule {
    public:
        explicit GraphicsModule(interfaces::IGameState* game_state);
        ~GraphicsModule() = default;
        
        
        bool initialize(int width, int height, const std::string& title);
        void shutdown();
        
        
        void begin_frame();
        void end_frame();
        void render_complete_scene();
        void render_loading_message(const std::string& message);
        
        
        void set_grid_size(int width, int height);
        void set_time_unit(int time);
        void update_camera_for_grid();
        void set_game_state(interfaces::IGameState* game_state);
        
        
        void set_network_command_callback(NetworkCommandCallback callback);
        void set_player_inventory_request_callback(PlayerInventoryRequestCallback callback);
        
        void notify_player_death(core::PlayerId player_id);
        void notify_player_spawn(core::PlayerId player_id);
        void add_level_up_effect(int x, int y);
        void remove_level_up_effect(int x, int y);
        void notify_game_end(const core::TeamName& winning_team);
        void add_broadcast_effect(core::PlayerId player_id, const std::string& message);
        void add_ejection_effect(core::PlayerId ejector_player_id);
        
        void set_selected_tile(int x, int y);
        void clear_selected_tile();
        bool has_selected_tile() const;
        std::pair<int, int> get_selected_tile() const;
        
        bool should_close() const;
        bool is_initialized() const { return initialized_; }
        
        
        MenuManager& menu_manager() { return *menu_manager_; }
        CameraController& camera_controller() { return *camera_controller_; }
        
    private:
        
        std::unique_ptr<MenuManager> menu_manager_;
        std::unique_ptr<CameraController> camera_controller_;
        std::unique_ptr<UIRenderer> ui_renderer_;
        std::unique_ptr<SceneRenderer> scene_renderer_;
        
        
        interfaces::IGameState* game_state_;
        int grid_width_;
        int grid_height_;
        int time_unit_;
        bool initialized_;
        
        
        NetworkCommandCallback network_command_callback_;
    };
} 