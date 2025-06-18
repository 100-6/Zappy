#include "Graphics/Input/MenuRenderer.hpp"
#include <cmath>

namespace zappy::graphics {
    void MenuRenderer::render_gradient_background(int screen_width, int screen_height) {
        
        for (int i = 0; i < screen_height; i++) {
            float alpha = 120.0f + (40.0f * i / screen_height);
            
            DrawRectangle(0, i, screen_width, 1, (Color){20, 15, 10, (unsigned char)alpha});
        }
    }
    
    void MenuRenderer::render_overlay_background(int screen_width, int screen_height) {
        
        DrawRectangle(0, 0, screen_width, screen_height, (Color){15, 10, 5, 180});
    }
    
    void MenuRenderer::render_panel_with_shadow(int x, int y, int width, int height) {
        
        DrawRectangle(x + 8, y + 8, width, height, (Color){0, 0, 0, 80});
        
        
        for (int i = 0; i < height; i++) {
            float gradient_factor = (float)i / height;
            Color panel_color = {
                (unsigned char)(45 + 15 * gradient_factor),  
                (unsigned char)(35 + 10 * gradient_factor),  
                (unsigned char)(25 + 5 * gradient_factor),   
                220
            };
            DrawRectangle(x, y + i, width, 1, panel_color);
        }
    }
    
    void MenuRenderer::render_panel_borders(int x, int y, int width, int height) {
        
        DrawRectangleLines(x - 1, y - 1, width + 2, height + 2, (Color){139, 115, 85, 200}); 
        DrawRectangleLines(x, y, width, height, (Color){101, 82, 62, 150}); 
    }
    
    void MenuRenderer::render_title_text(const char* text, int x, int y, int font_size, Color color) {
        draw_text_with_shadow(text, x, y, font_size, color, (Color){0, 0, 0, 120}, 3);
    }
    
    void MenuRenderer::render_instruction_text(const char* text, int x, int y, int font_size, Color color) {
        draw_text_with_shadow(text, x, y, font_size, color, (Color){0, 0, 0, 100}, 1);
    }
    
    void MenuRenderer::render_section_header(const char* text, int x, int y, Color color) {
        DrawText(text, x, y, 18, color);
    }
    
    void MenuRenderer::render_button(int x, int y, int width, int height, const char* text, 
                                    bool hovered, Color base_color, Color highlight_color, Color border_color) {
        
        if (hovered) {
            DrawRectangle(x + 4, y + 4, width, height, (Color){0, 0, 0, 80});
        }
        
        
        for (int i = 0; i < height; i++) {
            float gradient = (float)i / height;
            Color current_color = blend_colors(base_color, highlight_color, gradient);
            DrawRectangle(x, y + i, width, 1, current_color);
        }
        
        
        DrawRectangleLines(x, y, width, height, border_color);
        if (hovered) {
            
            DrawRectangleLines(x - 1, y - 1, width + 2, height + 2, border_color);
        }
        
        
        int font_size = 18;
        int text_width = MeasureText(text, font_size);
        int text_x = x + width / 2 - text_width / 2;
        int text_y = y + height / 2 - font_size / 2;
        
        
        draw_text_with_shadow(text, text_x, text_y, font_size, (Color){245, 235, 215, 255}); 
    }
    
    void MenuRenderer::render_gradient_line(int start_x, int end_x, int y, int screen_width) {
        
        for (int x = start_x; x < end_x; x++) {
            float distance_from_center = abs(x - screen_width / 2);
            float max_distance = (end_x - start_x) / 2;
            float alpha = 255 * (1.0f - distance_from_center / max_distance);
            
            DrawPixel(x, y, (Color){184, 134, 11, (unsigned char)alpha});
        }
    }
    
    void MenuRenderer::render_particle_effect(int screen_width, int screen_height) {
        static float particle_time = 0;
        particle_time += 0.02f;
        
        
        for (int i = 0; i < 20; i++) {
            float x = (float)(i * 97 % screen_width);
            float y = fmod(particle_time * 50 + i * 23, screen_height);
            float alpha = 30 + 20 * sin(particle_time + i);
            
            
            if (i % 2 == 0) {
                DrawPixel((int)x, (int)y, (Color){218, 165, 32, (unsigned char)alpha}); 
            } else {
                DrawPixel((int)x, (int)y, (Color){160, 82, 45, (unsigned char)alpha}); 
            }
        }
    }
    
    Color MenuRenderer::blend_colors(Color base, Color highlight, float factor) {
        return {
            (unsigned char)(base.r + (highlight.r - base.r) * factor),
            (unsigned char)(base.g + (highlight.g - base.g) * factor),
            (unsigned char)(base.b + (highlight.b - base.b) * factor),
            255
        };
    }
    
    void MenuRenderer::draw_text_with_shadow(const char* text, int x, int y, int font_size, 
                                           Color text_color, Color shadow_color, int shadow_offset) {
        DrawText(text, x + shadow_offset, y + shadow_offset, font_size, shadow_color);
        DrawText(text, x, y, font_size, text_color);
    }
} 