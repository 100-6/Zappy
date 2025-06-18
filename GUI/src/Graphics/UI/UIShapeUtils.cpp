#include "Graphics/UI/UIShapeUtils.hpp"
#include <cmath>

namespace zappy::graphics {
    
    
    Color UIShapeUtils::ClashTheme::background_top = (Color){45, 35, 25, 240};
    Color UIShapeUtils::ClashTheme::background_bottom = (Color){25, 20, 15, 240};
    Color UIShapeUtils::ClashTheme::border_wood = (Color){139, 115, 85, 180};
    Color UIShapeUtils::ClashTheme::text_parchment = (Color){245, 235, 215, 255};
    Color UIShapeUtils::ClashTheme::shadow = (Color){0, 0, 0, 180};
    
    Color UIShapeUtils::ClashTheme::team_colors[10] = {
        (Color){34, 139, 34, 255},    
        (Color){160, 82, 45, 255},    
        (Color){85, 107, 47, 255},    
        (Color){218, 165, 32, 255},   
        (Color){184, 134, 11, 255},   
        (Color){107, 142, 35, 255},   
        (Color){139, 69, 19, 255},    
        (Color){46, 125, 50, 255},    
        (Color){255, 140, 0, 255},    
        (Color){205, 133, 63, 255}    
    };
    
    void UIShapeUtils::draw_rounded_rectangle(int x, int y, int width, int height, int radius, Color color) {
        
        DrawRectangle(x + radius, y, width - 2 * radius, height, color);
        DrawRectangle(x, y + radius, width, height - 2 * radius, color);
        
        
        DrawCircle(x + radius, y + radius, radius, color);                              
        DrawCircle(x + width - radius, y + radius, radius, color);                      
        DrawCircle(x + radius, y + height - radius, radius, color);                     
        DrawCircle(x + width - radius, y + height - radius, radius, color);             
    }
    
    void UIShapeUtils::draw_rounded_rectangle_lines(int x, int y, int width, int height, int radius, Color color) {
        
        DrawRectangle(x + radius, y, width - 2 * radius, 1, color);                     
        DrawRectangle(x + radius, y + height - 1, width - 2 * radius, 1, color);       
        DrawRectangle(x, y + radius, 1, height - 2 * radius, color);                   
        DrawRectangle(x + width - 1, y + radius, 1, height - 2 * radius, color);       
        
        
        for (int i = 0; i <= radius; i++) {
            for (int j = 0; j <= radius; j++) {
                int dx = radius - i;
                int dy = radius - j;
                int dist_sq = dx * dx + dy * dy;
                int radius_sq = radius * radius;
                
                
                if (dist_sq >= (radius - 1) * (radius - 1) && dist_sq <= radius_sq) {
                    DrawPixel(x + i, y + j, color);                                      
                    DrawPixel(x + width - 1 - i, y + j, color);                          
                    DrawPixel(x + i, y + height - 1 - j, color);                         
                    DrawPixel(x + width - 1 - i, y + height - 1 - j, color);             
                }
            }
        }
    }
    
    void UIShapeUtils::draw_rounded_gradient(int x, int y, int width, int height, int radius, 
                                           Color top_color, Color bottom_color) {
        
        for (int i = 0; i < height; i++) {
            float factor = (float)i / height;
            Color blend = {
                (unsigned char)(top_color.r * (1 - factor) + bottom_color.r * factor),
                (unsigned char)(top_color.g * (1 - factor) + bottom_color.g * factor),
                (unsigned char)(top_color.b * (1 - factor) + bottom_color.b * factor),
                (unsigned char)(top_color.a * (1 - factor) + bottom_color.a * factor)
            };
            
            
            if (i < radius) {
                
                int line_reduction = radius - (int)sqrt(radius * radius - (radius - i) * (radius - i));
                DrawRectangle(x + line_reduction, y + i, width - 2 * line_reduction, 1, blend);
            } else if (i >= height - radius) {
                
                int bottom_i = height - 1 - i;
                int line_reduction = radius - (int)sqrt(radius * radius - (radius - bottom_i) * (radius - bottom_i));
                DrawRectangle(x + line_reduction, y + i, width - 2 * line_reduction, 1, blend);
            } else {
                
                DrawRectangle(x, y + i, width, 1, blend);
            }
        }
    }
} 