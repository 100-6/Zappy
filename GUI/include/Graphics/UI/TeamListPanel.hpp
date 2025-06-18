#pragma once
#include <raylib.h>
#include <vector>
#include <string>

namespace zappy::graphics {
    
    class TeamListPanel {
    public:
        TeamListPanel();
        ~TeamListPanel() = default;
        
        
        void render(const std::vector<std::string>& team_names);
        
        int get_panel_x() const { return last_panel_x; }
        int get_panel_y() const { return last_panel_y; }
        int get_panel_height() const { return last_panel_height; }
        
    private:
        
        static constexpr int MAX_TEAMS_PER_COLUMN = 6;
        static constexpr int CARD_HEIGHT = 45;
        static constexpr int CARD_SPACING = 8;
        static constexpr int HEADER_HEIGHT = 40;
        static constexpr int PADDING = 15;
        static constexpr int CARD_RADIUS = 8;
        static constexpr int PANEL_RADIUS = 12;
        
        
        void calculate_panel_layout(int num_teams, int screen_width, int screen_height,
                                   int& panel_x, int& panel_y, int& panel_width, int& panel_height,
                                   int& num_columns);
        
        
        void draw_panel_background(int panel_x, int panel_y, int panel_width, int panel_height);
        
        
        void draw_team_card(const std::string& team_name, int card_x, int card_y, 
                           int card_width, int team_index);
        
        
        void draw_team_emblem(int emblem_x, int emblem_y, int emblem_size, Color team_color);
        
        mutable int last_panel_x = 0;
        mutable int last_panel_y = 0;
        mutable int last_panel_height = 0;
    };
} 