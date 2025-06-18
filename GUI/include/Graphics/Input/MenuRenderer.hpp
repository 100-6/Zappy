#pragma once
#include <raylib.h>

namespace zappy::graphics {
    
    class MenuRenderer {
    public:
        MenuRenderer() = default;
        ~MenuRenderer() = default;
        
        
        void render_gradient_background(int screen_width, int screen_height);
        void render_overlay_background(int screen_width, int screen_height);
        
        
        void render_panel_with_shadow(int x, int y, int width, int height);
        void render_panel_borders(int x, int y, int width, int height);
        
        
        void render_title_text(const char* text, int x, int y, int font_size, Color color = {255, 215, 100, 255});
        void render_instruction_text(const char* text, int x, int y, int font_size, Color color = {180, 180, 200, 255});
        void render_section_header(const char* text, int x, int y, Color color);
        
        
        void render_button(int x, int y, int width, int height, const char* text, 
                          bool hovered, Color base_color, Color highlight_color, Color border_color);
        
        
        void render_gradient_line(int start_x, int end_x, int y, int screen_width);
        void render_particle_effect(int screen_width, int screen_height);
        
        
        Color blend_colors(Color base, Color highlight, float factor);
        
    private:
        void draw_text_with_shadow(const char* text, int x, int y, int font_size, 
                                  Color text_color, Color shadow_color = {0, 0, 0, 120}, int shadow_offset = 2);
    };
} 