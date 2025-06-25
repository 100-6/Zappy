#pragma once
#include "Core/Types.hpp"

namespace zappy::interfaces {
    class IGameState;
    class IRenderer {
    public:
        virtual ~IRenderer() = default;
        
        virtual bool initialize(int width, int height, const std::string& title) = 0;
        virtual void shutdown() = 0;
        virtual bool should_close() const = 0;
        
        virtual void begin_frame() = 0;
        virtual void end_frame() = 0;
        virtual void render_scene() = 0;
        
        virtual void render_message(const std::string& message) = 0;
        
        virtual void set_time_unit(int time) = 0;
        virtual void set_grid_size(int width, int height) = 0;
        virtual void update_camera_for_grid() = 0;
        virtual void set_game_state(IGameState* game_state) = 0;
        
        virtual void notify_player_death(core::PlayerId player_id) = 0;
        virtual void notify_player_spawn(core::PlayerId player_id) = 0;
        virtual void add_level_up_effect(int x, int y) = 0;
        virtual void remove_level_up_effect(int x, int y) = 0;
        virtual void notify_game_end(const core::TeamName& winning_team) = 0;
    };
}