#pragma once
#include <raylib.h>

namespace zappy::graphics {
    
    class DebugInfoPanel {
    public:
        DebugInfoPanel();
        ~DebugInfoPanel() = default;
        
        
        void render(int grid_width, int grid_height, bool debug_enabled, const Camera& camera, int time_unit);
        
    private:
        static constexpr int LINE_HEIGHT = 25;
        static constexpr int FONT_SIZE = 18;
        static constexpr int START_Y = 10;
        static constexpr int START_X = 10;
        
        Color text_color;
    };
} 