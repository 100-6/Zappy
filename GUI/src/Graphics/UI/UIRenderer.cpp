#include "Graphics/UI/UIRenderer.hpp"
#include "Graphics/UI/InstructionCard.hpp"
#include "Graphics/UI/TeamListPanel.hpp"
#include "Graphics/UI/DebugInfoPanel.hpp"

namespace zappy::graphics {
    UIRenderer::UIRenderer() 
        : instruction_card(std::make_unique<InstructionCard>())
        , team_list_panel(std::make_unique<TeamListPanel>())
        , debug_info_panel(std::make_unique<DebugInfoPanel>()) {
    }
    
    UIRenderer::~UIRenderer() = default;
    
    void UIRenderer::render_ui(int grid_width, int grid_height, bool menu_open, bool debug_enabled, 
                               const Camera& camera, const std::vector<std::string>& team_names, int time_unit) {
        
        debug_info_panel->render(grid_width, grid_height, debug_enabled, camera, time_unit);
        instruction_card->render(menu_open);
        team_list_panel->render(team_names);
    }
    
    void UIRenderer::render_message(const std::string& message) {
        DrawText(message.c_str(), 
                 GetScreenWidth() / 2 - MeasureText(message.c_str(), 30) / 2, 
                 GetScreenHeight() / 2 - 15, 
                 30, 
                 LIGHTGRAY);
    }
} 