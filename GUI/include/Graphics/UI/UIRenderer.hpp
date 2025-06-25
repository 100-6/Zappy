#pragma once
#include <raylib.h>
#include <string>
#include <vector>
#include <memory>
#include <optional>
#include "Interfaces/IGameState.hpp"


namespace zappy::graphics {
    class InstructionCard;
    class TeamListPanel;
    class DebugInfoPanel;
    class ResourceLegendPanel;
    class GameStatsPanel;
    class TileInfoPanel;
    class VictoryScreen;
}

namespace zappy::graphics {
    
    class UIRenderer {
    public:
        UIRenderer();
        ~UIRenderer(); 
        
        void render_ui(int grid_width, int grid_height, bool menu_open, bool debug_enabled, 
                      const Camera& camera, const std::vector<std::string>& team_names, int time_unit,
                      int player_count, int egg_count, interfaces::IGameState* game_state,
                      bool show_clans = true, bool show_resources = true, bool show_game_stats = true,
                      bool show_numbers = true);
        void render_message(const std::string& message);
        
        void set_selected_tile(int x, int y);
        void clear_selected_tile();
        bool has_selected_tile() const;
        std::pair<int, int> get_selected_tile() const;
        
        // Victory screen management
        void show_victory(const std::string& winning_team);
        void hide_victory();
        
    private:
        
        std::unique_ptr<InstructionCard> instruction_card;
        std::unique_ptr<TeamListPanel> team_list_panel;
        std::unique_ptr<DebugInfoPanel> debug_info_panel;
        std::unique_ptr<ResourceLegendPanel> resource_legend_panel;
        std::unique_ptr<GameStatsPanel> game_stats_panel;
        std::unique_ptr<TileInfoPanel> tile_info_panel;
        std::unique_ptr<VictoryScreen> victory_screen;
    };
} 