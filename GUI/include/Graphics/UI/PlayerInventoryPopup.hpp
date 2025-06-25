#pragma once
#include "Graphics/Input/MenuState.hpp"
#include "Graphics/Input/MenuRenderer.hpp"
#include "Interfaces/IGameState.hpp"
#include "Core/Types.hpp"
#include <raylib.h>
#include <optional>
#include <functional>

namespace zappy::graphics {
    
    using PlayerInventoryRequestCallback = std::function<void(core::PlayerId)>;
    
    class PlayerInventoryPopup {
    public:
        PlayerInventoryPopup(MenuState& state, MenuRenderer& renderer);
        ~PlayerInventoryPopup() = default;
        
        void render(interfaces::IGameState* game_state);
        void handle_input();
        
        void show_player_inventory(core::PlayerId player_id);
        void hide();
        bool is_shown() const;
        
        void set_inventory_request_callback(PlayerInventoryRequestCallback callback) {
            inventory_request_callback_ = callback;
        }
        
    private:
        struct PlayerInventoryInfo {
            core::PlayerId id;
            core::TeamName team;
            int level;
            core::Position position;
            std::array<int, 7> inventory;
            bool has_inventory_data;
        };
        
        void calculate_size();
        void render_content();
        void render_header();
        void render_player_info(const PlayerInventoryInfo& info);
        void render_inventory(const std::array<int, 7>& inventory);
        
        std::optional<PlayerInventoryInfo> gather_player_info(interfaces::IGameState* game_state);
        
        MenuState& state_;
        MenuRenderer& renderer_;
        
        int popup_width_, popup_height_;
        int popup_x_, popup_y_;
        
        std::optional<core::PlayerId> selected_player_id_;
        PlayerInventoryRequestCallback inventory_request_callback_;
        
        static constexpr int PANEL_WIDTH = 450;
        static constexpr int PANEL_HEIGHT = 300;
        static constexpr int PANEL_RADIUS = 12;
        static constexpr int PADDING = 20;
        static constexpr int HEADER_HEIGHT = 60;
        static constexpr int INVENTORY_ITEM_HEIGHT = 25;
    };
} 