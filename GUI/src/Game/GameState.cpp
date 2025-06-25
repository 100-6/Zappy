#include "Game/GameState.hpp"
#include <algorithm>

namespace zappy::game {
    GameState::GameState() : map_width_(0), map_height_(0), game_ended_(false), winning_team_("") {}
    
    void GameState::set_map_size(int width, int height) {
        map_width_ = width;
        map_height_ = height;
        tiles_.assign(height, std::vector<interfaces::TileContent>(width));
    }
    
    std::pair<int, int> GameState::get_map_size() const {
        return {map_width_, map_height_};
    }
    
    void GameState::update_tile(int x, int y, const interfaces::TileContent& content) {
        if (is_valid_position(x, y)) {
            tiles_[y][x] = content;
        }
    }

    void GameState::set_time_unit(int time) {
        time_unit_ = time;
    }
    
    const interfaces::TileContent& GameState::get_tile(int x, int y) const {
        if (is_valid_position(x, y)) {
            return tiles_[y][x];
        }
        return empty_tile_;
    }
    
    void GameState::add_player(const interfaces::Player& player) {
        players_[player.id] = player;
    }
    
    void GameState::update_player(core::PlayerId id, const interfaces::Player& player) {
        players_[id] = player;
    }
    
    void GameState::remove_player(core::PlayerId id) {
        players_.erase(id);
    }

    void GameState::add_egg(const interfaces::Egg& egg) {
        eggs_.push_back(egg);
    }

    void GameState::remove_egg(core::EggId id) {
        eggs_.erase(std::remove_if(eggs_.begin(), eggs_.end(),
                                   [id](const auto& e) { return e.id == id; }),
                     eggs_.end());
    }

    const std::vector<interfaces::Egg>& GameState::get_eggs() const {
        return eggs_;
    }
    
    std::optional<interfaces::Player> GameState::get_player(core::PlayerId id) const {
        auto it = players_.find(id);
        if (it != players_.end()) {
            return it->second;
        }
        return std::nullopt;
    }
    
    const std::unordered_map<core::PlayerId, interfaces::Player>& GameState::get_all_players() const {
        return players_;
    }
    
    size_t GameState::get_player_count() const {
        return players_.size();
    }
    
    bool GameState::is_valid_position(int x, int y) const {
        return x >= 0 && x < map_width_ && y >= 0 && y < map_height_;
    }
    
    void GameState::add_team_name(const core::TeamName& team_name) {
        
        auto it = std::find(team_names_.begin(), team_names_.end(), team_name);
        if (it == team_names_.end()) {
            team_names_.push_back(team_name);
        }
    }
    
    const std::vector<core::TeamName>& GameState::get_team_names() const {
        return team_names_;
    }
    
    void GameState::set_game_ended(bool ended) {
        game_ended_ = ended;
    }
    
    bool GameState::is_game_ended() const {
        return game_ended_;
    }
    
    void GameState::set_winning_team(const core::TeamName& team) {
        winning_team_ = team;
    }
    
    const core::TeamName& GameState::get_winning_team() const {
        return winning_team_;
    }
}