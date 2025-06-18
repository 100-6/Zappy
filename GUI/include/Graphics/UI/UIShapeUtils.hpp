#pragma once
#include <raylib.h>

namespace zappy::graphics {
    
    class UIShapeUtils {
    public:
        
        static void draw_rounded_rectangle(int x, int y, int width, int height, int radius, Color color);
        
        
        static void draw_rounded_rectangle_lines(int x, int y, int width, int height, int radius, Color color);
        
        
        static void draw_rounded_gradient(int x, int y, int width, int height, int radius, 
                                        Color top_color, Color bottom_color);
        
        
        struct ClashTheme {
            static Color background_top;      
            static Color background_bottom;   
            static Color border_wood;         
            static Color text_parchment;      
            static Color shadow;              
            
            
            static Color team_colors[10];
        };
    };
} 