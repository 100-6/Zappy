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
                               int player_count, int egg_count, interfaces::IGameState* game_state) {
        
        debug_info_panel->render(grid_width, grid_height, debug_enabled, camera, time_unit);
        instruction_card->render(menu_open);
        team_list_panel->render(team_names);
        
        
        if (!team_names.empty()) {
            resource_legend_panel->render(team_list_panel->get_panel_x(), 
                                        team_list_panel->get_panel_y(), 
                                        team_list_panel->get_panel_height(),
                                        game_state);
            
            
            if (game_stats_panel) {
                game_stats_panel->render(team_list_panel->get_panel_x(), 
                                       team_list_panel->get_panel_y(), 
                                       team_list_panel->get_panel_height(),
                                       220, 
                                       player_count, 
                                       egg_count);
            }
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