#include "Graphics/Input/KeybindsPopup.hpp"

namespace zappy::graphics {
    KeybindsPopup::KeybindsPopup(MenuState& state, MenuRenderer& renderer)
        : state_(state), renderer_(renderer) {
        
        
        camera_keys_[0] = {"W", "Avancer"};
        camera_keys_[1] = {"S", "Reculer"};
        camera_keys_[2] = {"A", "Aller à gauche"};
        camera_keys_[3] = {"D", "Aller à droite"};
        camera_keys_[4] = {"ESPACE", "Monter"};
        camera_keys_[5] = {"CTRL GAUCHE", "Descendre"};
        camera_keys_[6] = {"Souris", "Rotation de la caméra"};
        camera_keys_[7] = {"F", "Verrouiller/déverrouiller la caméra"};
        
        interface_keys_[0] = {"ÉCHAPPEMENT", "Ouvrir/fermer ce menu"};
        interface_keys_[1] = {"T", "Modifier le Time Unit"};
        interface_keys_[2] = {"TAB", "Afficher la liste des joueurs"};
        interface_keys_[3] = {"H", "Activer/désactiver les hitboxes"};
        interface_keys_[4] = {"G", "Activer/désactiver l'herbe"};
        interface_keys_[5] = {"V", "Basculer en mode 2D/3D"};
        
        
        sections_[0] = {"CAMÉRA", camera_keys_, 8, {34, 139, 34, 255}};      
        sections_[1] = {"INTERFACE", interface_keys_, 6, {218, 165, 32, 255}}; 
    }
    
    void KeybindsPopup::render() {
        calculate_adaptive_size();
        
        
        renderer_.render_overlay_background(GetScreenWidth(), GetScreenHeight());
        
        
        renderer_.render_panel_with_shadow(popup_x_, popup_y_, popup_width_, popup_height_);
        renderer_.render_panel_borders(popup_x_, popup_y_, popup_width_, popup_height_);
        
        render_content();
        render_keybind_sections();
    }
    
    void KeybindsPopup::handle_input() {
        
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && !state_.is_keybinds_just_opened()) {
            state_.set_keybinds_shown(false);
        }
        
        
        if (state_.is_keybinds_just_opened()) {
            state_.set_keybinds_just_opened(false);
        }
    }
    
    void KeybindsPopup::calculate_adaptive_size() {
        
        max_key_width_ = 0;
        max_desc_width_ = 0;
        
        
        for (int s = 0; s < 2; s++) {
            KeybindSection& section = sections_[s];
            for (int i = 0; i < section.count; i++) {
                int key_w = MeasureText(section.entries[i].key, 16);
                int desc_w = MeasureText(section.entries[i].description, 16);
                if (key_w > max_key_width_) max_key_width_ = key_w;
                if (desc_w > max_desc_width_) max_desc_width_ = desc_w;
            }
        }
        
        
        int content_width = max_key_width_ + max_desc_width_ + 120; 
        popup_width_ = content_width < 400 ? 400 : (content_width > 600 ? 600 : content_width);
        
        
        int line_height = 25;
        int section_spacing = 20;
        int header_height = 30;
        int title_area = 80;
        int padding = 60;
        
        int total_entries = 0;
        for (int s = 0; s < 2; s++) {
            total_entries += sections_[s].count;
        }
        
        popup_height_ = title_area + (2 * header_height) + (total_entries * line_height) + 
                       section_spacing + padding;
        
        
        popup_x_ = GetScreenWidth() / 2 - popup_width_ / 2;
        popup_y_ = GetScreenHeight() / 2 - popup_height_ / 2;
        
        
        left_column_x_ = popup_x_ + 40;
        right_column_x_ = popup_x_ + max_key_width_ + 80;
    }
    
    void KeybindsPopup::render_content() {
        
        const char* title = "Parchemin des Contrôles";
        int title_font_size = 32;
        int title_width = MeasureText(title, title_font_size);
        int title_x = popup_x_ + popup_width_ / 2 - title_width / 2;
        int title_y = popup_y_ + 25;
        
        
        renderer_.render_title_text(title, title_x, title_y, title_font_size, (Color){218, 165, 32, 255});
        
        
        const char* instruction = "Cliquez ou appuyez sur ÉCHAPPEMENT pour fermer";
        int instruction_font_size = 14;
        int instruction_width = MeasureText(instruction, instruction_font_size);
        int instruction_x = popup_x_ + popup_width_ / 2 - instruction_width / 2;
        int instruction_y = title_y + 45;
        
        
        renderer_.render_instruction_text(instruction, instruction_x, instruction_y, instruction_font_size, (Color){245, 235, 215, 255});
        
        
        int line_y = instruction_y + 25;
        renderer_.render_gradient_line(popup_x_ + 50, popup_x_ + popup_width_ - 50, line_y, GetScreenWidth());
    }
    
    void KeybindsPopup::render_keybind_sections() {
        int current_y = popup_y_ + 140; 
        int line_height = 25;
        int section_spacing = 20;
        
        for (int s = 0; s < 2; s++) {
            KeybindSection& section = sections_[s];
            
            
            renderer_.render_section_header(section.title, left_column_x_, current_y, section.color);
            current_y += 30;
            
            
            for (int i = 0; i < section.count; i++) {
                
                DrawText(section.entries[i].key, left_column_x_, current_y, 16, (Color){184, 134, 11, 255});
                
                
                DrawText(section.entries[i].description, right_column_x_, current_y, 16, (Color){245, 235, 215, 255});
                
                current_y += line_height;
            }
            
            current_y += section_spacing;
        }
    }
} 