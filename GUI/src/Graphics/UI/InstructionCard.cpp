#include "Graphics/UI/InstructionCard.hpp"
#include "Graphics/UI/UIShapeUtils.hpp"

namespace zappy::graphics {
    
    InstructionCard::InstructionCard() 
        : instruction_text("Appuyez sur [ECHAP] pour ouvrir le menu")
        , font_size(20)
        , padding(15)
        , radius(8) {
    }
    
    void InstructionCard::render(bool menu_open) {
        if (menu_open) {
            return; 
        }
        
        int screen_width = GetScreenWidth();
        int screen_height = GetScreenHeight();
        
        int card_x, card_y, card_width, card_height;
        calculate_card_bounds(screen_width, screen_height, card_x, card_y, card_width, card_height);
        
        
        UIShapeUtils::draw_rounded_gradient(card_x, card_y, card_width, card_height, radius,
                                          UIShapeUtils::ClashTheme::background_top,
                                          UIShapeUtils::ClashTheme::background_bottom);
        
        
        UIShapeUtils::draw_rounded_rectangle_lines(card_x, card_y, card_width, card_height, 
                                                 radius, UIShapeUtils::ClashTheme::border_wood);
        
        
        int text_width = MeasureText(instruction_text, font_size);
        int text_x = screen_width / 2 - text_width / 2;
        int text_y = screen_height - 60;
        
        
        DrawText(instruction_text, text_x + 1, text_y + 1, font_size, UIShapeUtils::ClashTheme::shadow); 
        DrawText(instruction_text, text_x, text_y, font_size, UIShapeUtils::ClashTheme::text_parchment); 
    }
    
    void InstructionCard::calculate_card_bounds(int screen_width, int screen_height, 
                                              int& card_x, int& card_y, int& card_width, int& card_height) {
        int text_width = MeasureText(instruction_text, font_size);
        
        
        int text_x = screen_width / 2 - text_width / 2;
        int text_y = screen_height - 60;
        
        
        card_width = text_width + padding * 2;
        card_height = font_size + padding;
        card_x = text_x - padding;
        card_y = text_y - padding / 2;
    }
} 