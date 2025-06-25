#pragma once
#include "Core/Types.hpp"
#include <unordered_map>
#include <vector>
#include <array>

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
        std::array<int, 7> inventory{};
    };

    struct Egg {
        core::EggId id;
        core::PlayerId player_id;
        core::Position position;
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
        virtual const std::unordered_map<core::PlayerId, Player>& get_all_players() const = 0;
        virtual size_t get_player_count() const = 0;
        virtual void set_time_unit(int time) = 0;

        virtual void add_egg(const Egg& egg) = 0;
        virtual void remove_egg(core::EggId id) = 0;
        virtual const std::vector<Egg>& get_eggs() const = 0;
        
        virtual void add_team_name(const core::TeamName& team_name) = 0;
        virtual const std::vector<core::TeamName>& get_team_names() const = 0;
        
        // Game end functionality
        virtual void set_game_ended(bool ended) = 0;
        virtual bool is_game_ended() const = 0;
        virtual void set_winning_team(const core::TeamName& team) = 0;
        virtual const core::TeamName& get_winning_team() const = 0;
    };
}