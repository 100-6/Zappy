#include "Commands/Game/GameEndCommand.hpp"
#include <iostream>

namespace zappy::commands {
    GameEndCommand::GameEndCommand(const core::TeamName& winning_team)
        : BaseCommand("seg"), winning_team_(winning_team) {
    }
    
    void GameEndCommand::execute(interfaces::IGameState& game_state, interfaces::IRenderer& renderer) {
        std::cout << "Game has ended! Winning team: " << winning_team_ << std::endl;
        
        // Set the game state to ended
        game_state.set_game_ended(true);
        game_state.set_winning_team(winning_team_);
        
        // Notify the renderer about game end
        renderer.notify_game_end(winning_team_);
    }
}
