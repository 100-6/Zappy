#include "Graphics/UI/TeamListPanel.hpp"
#include "Graphics/UI/UIShapeUtils.hpp"
#include <algorithm>

namespace zappy::graphics {
    
    TeamListPanel::TeamListPanel() {
    }
    
    void TeamListPanel::render(const std::vector<std::string>& team_names) {
        if (team_names.empty()) {
            return;
        }
        
        int screen_width = GetScreenWidth();
        int screen_height = GetScreenHeight();
        int num_teams = static_cast<int>(team_names.size());
        
        int panel_x, panel_y, panel_width, panel_height, num_columns;
        calculate_panel_layout(num_teams, screen_width, screen_height, 
                              panel_x, panel_y, panel_width, panel_height, num_columns);
        
        // Dessiner le fond et l'en-tête du panel
        draw_panel_background(panel_x, panel_y, panel_width, panel_height);
        
        // Rendu des équipes par colonnes avec cartes arrondies
        int current_team = 0;
        for (int col = 0; col < num_columns; col++) {
            int col_x = panel_x + PADDING + col * (180 + 10); // card_width = 180
            int teams_in_this_column = std::min(MAX_TEAMS_PER_COLUMN, num_teams - current_team);
            
            for (int row = 0; row < teams_in_this_column; row++) {
                if (current_team >= num_teams) break;
                
                const auto& team_name = team_names[current_team];
                
                // Position de la carte
                int card_x = col_x;
                int card_y = panel_y + HEADER_HEIGHT + row * (CARD_HEIGHT + CARD_SPACING);
                
                draw_team_card(team_name, card_x, card_y, 180, current_team);
                current_team++;
            }
        }
    }
    
    void TeamListPanel::calculate_panel_layout(int num_teams, int screen_width, int screen_height,
                                              int& panel_x, int& panel_y, int& panel_width, int& panel_height,
                                              int& num_columns) {
        // Calcul du nombre de colonnes nécessaires
        num_columns = (num_teams + MAX_TEAMS_PER_COLUMN - 1) / MAX_TEAMS_PER_COLUMN;
        
        // Calcul des dimensions du panel
        int card_width = 180;
        panel_width = num_columns * card_width + (num_columns - 1) * 10 + PADDING * 2;
        int teams_in_first_column = std::min(num_teams, MAX_TEAMS_PER_COLUMN);
        panel_height = HEADER_HEIGHT + teams_in_first_column * (CARD_HEIGHT + CARD_SPACING) + PADDING;
        
        // Position du panel (coin supérieur droit avec marge) - décalé de 50 pixels vers le bas
        panel_x = screen_width - panel_width - 20;
        panel_y = 70; // Changé de 20 à 70 (20 + 50)
        
        // Assurer que le panel reste dans l'écran
        if (panel_x < 20) panel_x = 20;
        if (panel_y + panel_height > screen_height - 20) {
            panel_y = screen_height - panel_height - 20;
        }
    }
    
    void TeamListPanel::draw_panel_background(int panel_x, int panel_y, int panel_width, int panel_height) {
        // Fond principal avec dégradé bois/forêt et coins arrondis
        UIShapeUtils::draw_rounded_gradient(panel_x, panel_y, panel_width, panel_height, PANEL_RADIUS,
                                          UIShapeUtils::ClashTheme::background_top,
                                          UIShapeUtils::ClashTheme::background_bottom);
        
        // Bordures avec effet bois sculptées et arrondies
        UIShapeUtils::draw_rounded_rectangle_lines(panel_x, panel_y, panel_width, panel_height, 
                                                 PANEL_RADIUS, UIShapeUtils::ClashTheme::border_wood);
        UIShapeUtils::draw_rounded_rectangle_lines(panel_x - 1, panel_y - 1, panel_width + 2, panel_height + 2, 
                                                 PANEL_RADIUS + 1, (Color){101, 82, 62, 150});
        
        // En-tête avec titre
        const char* title = "Clans";
        int title_font_size = 22;
        int title_width = MeasureText(title, title_font_size);
        int title_x = panel_x + panel_width / 2 - title_width / 2;
        int title_y = panel_y + 8;
        
        // Ombre du titre
        DrawText(title, title_x + 2, title_y + 2, title_font_size, (Color){0, 0, 0, 180});
        // Titre principal avec couleur or/bronze
        DrawText(title, title_x, title_y, title_font_size, (Color){218, 165, 32, 255}); // Or foncé
        
        // Ligne de séparation avec dégradé naturel
        int sep_y = panel_y + HEADER_HEIGHT - 5;
        for (int x = 0; x < panel_width - 20; x++) {
            float alpha = 1.0f - (2.0f * abs(x - (panel_width - 20) / 2) / (panel_width - 20));
            Color line_color = (Color){139, 115, 85, (unsigned char)(alpha * 180)}; // Brun clair dégradé
            DrawRectangle(panel_x + 10 + x, sep_y, 1, 2, line_color);
        }
    }
    
    void TeamListPanel::draw_team_card(const std::string& team_name, int card_x, int card_y, 
                                      int card_width, int team_index) {
        // Fond de carte avec dégradé bois naturel et coins arrondis
        Color card_bg_top = (Color){75, 60, 40, 200};    // Brun clair
        Color card_bg_bottom = (Color){60, 45, 30, 200}; // Brun chaud
        
        UIShapeUtils::draw_rounded_gradient(card_x, card_y, card_width, CARD_HEIGHT, CARD_RADIUS,
                                          card_bg_top, card_bg_bottom);
        
        // Bordure de la carte avec tons bois et coins arrondis
        UIShapeUtils::draw_rounded_rectangle_lines(card_x, card_y, card_width, CARD_HEIGHT, 
                                                 CARD_RADIUS, UIShapeUtils::ClashTheme::border_wood);
        
        // Emblème du clan (losange)
        int emblem_x = card_x + 22;
        int emblem_y = card_y + CARD_HEIGHT / 2;
        int emblem_size = 7;
        Color team_color = UIShapeUtils::ClashTheme::team_colors[team_index % 10];
        
        draw_team_emblem(emblem_x, emblem_y, emblem_size, team_color);
        
        // Nom de l'équipe
        int text_x = card_x + 45;
        int text_y = card_y + CARD_HEIGHT / 2 - 8;
        int max_text_width = card_width - 55;
        
        // Tronquer le nom si nécessaire
        std::string display_name = team_name;
        while (MeasureText(display_name.c_str(), 16) > max_text_width && !display_name.empty()) {
            display_name = display_name.substr(0, display_name.length() - 1);
        }
        if (display_name != team_name && !display_name.empty()) {
            display_name += "...";
        }
        
        // Ombre du texte
        DrawText(display_name.c_str(), text_x + 1, text_y + 1, 16, (Color){0, 0, 0, 120});
        // Texte principal avec couleur parchemin
        DrawText(display_name.c_str(), text_x, text_y, 16, UIShapeUtils::ClashTheme::text_parchment);
    }
    
    void TeamListPanel::draw_team_emblem(int emblem_x, int emblem_y, int emblem_size, Color team_color) {
        // Ombre de l'emblème
        Vector2 diamond_shadow[] = {
            {(float)(emblem_x + 1), (float)(emblem_y - emblem_size + 1)},
            {(float)(emblem_x + emblem_size + 1), (float)(emblem_y + 1)},
            {(float)(emblem_x + 1), (float)(emblem_y + emblem_size + 1)},
            {(float)(emblem_x - emblem_size + 1), (float)(emblem_y + 1)}
        };
        DrawTriangleFan(diamond_shadow, 4, (Color){0, 0, 0, 100});
        
        // Emblème principal (losange)
        Vector2 diamond[] = {
            {(float)emblem_x, (float)(emblem_y - emblem_size)},
            {(float)(emblem_x + emblem_size), (float)emblem_y},
            {(float)emblem_x, (float)(emblem_y + emblem_size)},
            {(float)(emblem_x - emblem_size), (float)emblem_y}
        };
        DrawTriangleFan(diamond, 4, team_color);
        
        // Contour doré de l'emblème
        for (int i = 0; i < 4; i++) {
            Vector2 start = diamond[i];
            Vector2 end = diamond[(i + 1) % 4];
            DrawLineEx(start, end, 1.0f, (Color){255, 215, 0, 180}); // Or
        }
    }
}