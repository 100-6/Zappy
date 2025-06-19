#include "Graphics/UI/UIRenderer.hpp"
#include "Graphics/UI/InstructionCard.hpp"
#include "Graphics/UI/TeamListPanel.hpp"
#include "Graphics/UI/DebugInfoPanel.hpp"
#include "Graphics/UI/ResourceLegendPanel.hpp"
#include "Graphics/UI/GameStatsPanel.hpp"

namespace zappy::graphics {
    UIRenderer::UIRenderer() 
        : instruction_card(std::make_unique<InstructionCard>())
        , team_list_panel(std::make_unique<TeamListPanel>())
        , debug_info_panel(std::make_unique<DebugInfoPanel>())
        , resource_legend_panel(std::make_unique<ResourceLegendPanel>())
        , game_stats_panel(std::make_unique<GameStatsPanel>()) {
    }
    
    UIRenderer::~UIRenderer() = default;
    
    void UIRenderer::render_ui(int grid_width, int grid_height, bool menu_open, bool debug_enabled, 
                               const Camera& camera, const std::vector<std::string>& team_names, int time_unit,
                               int player_count, int egg_count, interfaces::IGameState* game_state,
                               bool show_clans, bool show_resources, bool show_game_stats, bool show_numbers) {
        
        debug_info_panel->render(grid_width, grid_height, debug_enabled, camera, time_unit);
        instruction_card->render(menu_open);
        
        
        int panel_x, panel_y, panel_height;
        
        
        if (show_clans) {
            team_list_panel->render(team_names);
            panel_x = team_list_panel->get_panel_x();
            panel_y = team_list_panel->get_panel_y();
            panel_height = team_list_panel->get_panel_height();
        } else {
            
            int screen_width = GetScreenWidth();
            panel_x = screen_width - 200 - 20;  
            panel_y = 70;  
            panel_height = 0;  
        }
        
        
        if (show_resources && !team_names.empty()) {
            resource_legend_panel->render(panel_x, panel_y, panel_height, game_state, show_numbers);
        }
        
        
        if (show_game_stats && game_stats_panel) {
            int resource_panel_height = (show_resources && !team_names.empty()) ? 220 : 0;
            game_stats_panel->render(panel_x, panel_y, panel_height, resource_panel_height, 
                                   player_count, egg_count, show_numbers);
        }
    }
    
    void UIRenderer::render_message(const std::string& message) {
        DrawText(message.c_str(), 
                 GetScreenWidth() / 2 - MeasureText(message.c_str(), 30) / 2, 
                 GetScreenHeight() / 2 - 15, 
                 30, 
                 LIGHTGRAY);
    }
} 