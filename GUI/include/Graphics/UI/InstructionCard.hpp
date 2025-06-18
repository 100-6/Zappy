#pragma once
#include <raylib.h>

namespace zappy::graphics {
    
    class InstructionCard {
    public:
        InstructionCard();
        ~InstructionCard() = default;
        
        
        void render(bool menu_open);
        
    private:
        const char* instruction_text;
        int font_size;
        int padding;
        int radius;
        
        
        void calculate_card_bounds(int screen_width, int screen_height, 
                                 int& card_x, int& card_y, int& card_width, int& card_height);
    };
} 