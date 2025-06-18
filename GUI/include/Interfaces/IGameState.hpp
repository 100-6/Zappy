#pragma once
#include "Core/Types.hpp"
#include <unordered_map>

namespace zappy::interfaces {
    struct TileContent {
        std::array<int, 7> resources{};
        std::vector<core::PlayerId> players;
    };
    
    struct Player {
        core::PlayerId id;
        core::Position position;
        core::Direction orientation;
        int level;
        core::TeamName team;
    };
    
    class IGameState {
    public:
        virtual ~IGameState() = default;
        
        virtual void set_map_size(int width, int height) = 0;
        virtual std::pair<int, int> get_map_size() const = 0;
        
        virtual void update_tile(int x, int y, const TileContent& content) = 0;
        virtual const TileContent& get_tile(int x, int y) const = 0;
        
        virtual void add_player(const Player& player) = 0;
        virtual void update_player(core::PlayerId id, const Player& player) = 0;
        virtual void remove_player(core::PlayerId id) = 0;
        virtual std::optional<Player> get_player(core::PlayerId id) const = 0;
        virtual void set_time_unit(int time) = 0;
        
        virtual void add_team_name(const core::TeamName& team_name) = 0;
        virtual const std::vector<core::TeamName>& get_team_names() const = 0;
    };
}