#include "Commands/Game/PlayerLevelCommand.hpp"
#include "Interfaces/IGameState.hpp"
#include "Core/Types.hpp"
#include <iostream>

namespace zappy::commands {
    PlayerLevelCommand::PlayerLevelCommand(core::PlayerId id, int level)
        : BaseCommand("plv"), player_id_(id), level_(level) {
    }
    
    void PlayerLevelCommand::execute(interfaces::IGameState& game_state, interfaces::IRenderer& ) {
        auto player_opt = game_state.get_player(player_id_);
        if (player_opt.has_value()) {
            interfaces::Player updated_player = player_opt.value();
            updated_player.level = level_;
            
            // Debug output commented for performance
            // std::cout << "DEBUG: Updating player " << player_id_ 
            //           << " level to " << level_ << std::endl;
            
            game_state.update_player(player_id_, updated_player);
        } else {
            std::cout << "WARNING: Player " << player_id_ << " not found for level update" << std::endl;
        }
    }
}
