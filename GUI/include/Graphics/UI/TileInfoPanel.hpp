#pragma once
#include "Interfaces/IGameState.hpp"
#include <raylib.h>
#include <optional>

namespace zappy::graphics {
    class TileInfoPanel {
    public:
        TileInfoPanel();
        ~TileInfoPanel() = default;
        
        void render(interfaces::IGameState* game_state);
        void set_selected_tile(int x, int y);
        void clear_selection();
        bool has_selection() const;
        std::pair<int, int> get_selected_tile() const;
        
    private:
        void render_panel_background(int panel_x, int panel_y, int panel_width, int panel_height);
        void render_tile_coordinates(int panel_x, int panel_y);
        void render_tile_resources(const interfaces::TileContent& content, int panel_x, int start_y);
        void render_tile_players(interfaces::IGameState* game_state, int panel_x, int start_y);
        void render_tile_eggs(interfaces::IGameState* game_state, int panel_x, int start_y);
        
        std::optional<std::pair<int, int>> selected_tile_;
        
        static constexpr int PANEL_WIDTH = 400;
        static constexpr int PANEL_HEIGHT = 180;
        static constexpr int PANEL_RADIUS = 12;
        static constexpr int HEADER_HEIGHT = 40;
        static constexpr int PADDING = 15;
        static constexpr int SECTION_SPACING = 10;
        static constexpr int LINE_HEIGHT = 18;
    };
} 