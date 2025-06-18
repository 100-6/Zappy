#include "Graphics/UI/DebugInfoPanel.hpp"

namespace zappy::graphics {
    
    DebugInfoPanel::DebugInfoPanel() 
        : text_color(DARKGRAY) {
    }
    
    void DebugInfoPanel::render(int grid_width, int grid_height, bool debug_enabled, const Camera& camera, int time_unit) {
        if (!debug_enabled) {
            return; 
        }
        
        int y_offset = START_Y;
        
        
        if (grid_width > 0) {
            DrawText(TextFormat("Taille de la map: %dx%d", grid_width, grid_height), 
                    START_X, y_offset, FONT_SIZE, text_color);
            y_offset += LINE_HEIGHT;
        }
        
        
        DrawText(TextFormat("Position caméra: (%.1f, %.1f, %.1f)", 
                          camera.position.x, camera.position.y, camera.position.z), 
                START_X, y_offset, FONT_SIZE, text_color);
        y_offset += LINE_HEIGHT;
        
        DrawText(TextFormat("Cible caméra: (%.1f, %.1f, %.1f)", 
                          camera.target.x, camera.target.y, camera.target.z), 
                START_X, y_offset, FONT_SIZE, text_color);
        y_offset += LINE_HEIGHT;

        DrawText(TextFormat("Time Unit: (%d)", time_unit),
                START_X, y_offset, FONT_SIZE, text_color);
    }
} 