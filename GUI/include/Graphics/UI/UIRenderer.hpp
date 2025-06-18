#pragma once
#include <raylib.h>
#include <string>
#include <vector>
#include <memory>


namespace zappy::graphics {
    class InstructionCard;
    class TeamListPanel;
    class DebugInfoPanel;
    class ResourceLegendPanel;
}

namespace zappy::graphics {
    
    class UIRenderer {
    public:
        UIRenderer();
        ~UIRenderer(); 
        
        void render_ui(int grid_width, int grid_height, bool menu_open, bool debug_enabled, 
                      const Camera& camera, const std::vector<std::string>& team_names, int time_unit);
        void render_message(const std::string& message);
        
    private:
        
        std::unique_ptr<InstructionCard> instruction_card;
        std::unique_ptr<TeamListPanel> team_list_panel;
        std::unique_ptr<DebugInfoPanel> debug_info_panel;
        std::unique_ptr<ResourceLegendPanel> resource_legend_panel;
    };
} 