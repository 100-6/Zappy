#pragma once
#include "Graphics/Input/MenuState.hpp"
#include "Graphics/Input/MenuRenderer.hpp"
#include "Interfaces/IGameState.hpp"
#include <raylib.h>
#include <unordered_set>

namespace zappy::graphics {
    
    class PlayerListPopup {
    public:
        PlayerListPopup(MenuState& state, MenuRenderer& renderer);
        ~PlayerListPopup() = default;
        
        void render(interfaces::IGameState* game_state);
        void handle_input();
        
        void mark_player_as_dead(core::PlayerId player_id);
        void mark_player_as_alive(core::PlayerId player_id);
        bool is_player_dead(core::PlayerId player_id) const;
        
    private:
        struct PlayerDisplayInfo {
            core::PlayerId id;
            core::TeamName team;
            int level;
            bool is_dead;
        };
        
        void calculate_adaptive_size(const std::vector<PlayerDisplayInfo>& players);
        void render_content();
        void render_player_list(const std::vector<PlayerDisplayInfo>& players);
        void render_header();
        
        std::vector<PlayerDisplayInfo> gather_player_info(interfaces::IGameState* game_state);
        
        MenuState& state_;
        MenuRenderer& renderer_;
        
        int popup_width_, popup_height_;
        int popup_x_, popup_y_;
        
        int id_column_width_;
        int team_column_width_;
        int level_column_width_;
        
        std::unordered_set<core::PlayerId> dead_players_;
        
        int scroll_offset_;
        int max_visible_players_;
    };
} 