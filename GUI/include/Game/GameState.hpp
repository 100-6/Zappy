#pragma once
#include "Interfaces/IGameState.hpp"
#include <vector>

namespace zappy::game {
    class GameState : public interfaces::IGameState {
    public:
        GameState();
        ~GameState() override = default;
        
        void set_map_size(int width, int height) override;
        std::pair<int, int> get_map_size() const override;
        
        void update_tile(int x, int y, const interfaces::TileContent& content) override;
        const interfaces::TileContent& get_tile(int x, int y) const override;
        
        void add_player(const interfaces::Player& player) override;
        void update_player(core::PlayerId id, const interfaces::Player& player) override;
        void remove_player(core::PlayerId id) override;
        void set_time_unit(int time) override;

        std::optional<interfaces::Player> get_player(core::PlayerId id) const override;
        const std::unordered_map<core::PlayerId, interfaces::Player>& get_all_players() const override;
        size_t get_player_count() const override;

        void add_egg(const interfaces::Egg& egg) override;
        void remove_egg(core::EggId id) override;
        const std::vector<interfaces::Egg>& get_eggs() const override;
        
        void add_team_name(const core::TeamName& team_name) override;
        const std::vector<core::TeamName>& get_team_names() const override;
        
        // Game end functionality
        void set_game_ended(bool ended) override;
        bool is_game_ended() const override;
        void set_winning_team(const core::TeamName& team) override;
        const core::TeamName& get_winning_team() const override;
        
    private:
        bool is_valid_position(int x, int y) const;
        
        int map_width_;
        int map_height_;
        int time_unit_;
        std::vector<std::vector<interfaces::TileContent>> tiles_;
        std::unordered_map<core::PlayerId, interfaces::Player> players_;
        
        mutable interfaces::TileContent empty_tile_;
        std::vector<core::TeamName> team_names_;
        std::vector<interfaces::Egg> eggs_;
        
        // Game end state
        bool game_ended_;
        core::TeamName winning_team_;
    };
}