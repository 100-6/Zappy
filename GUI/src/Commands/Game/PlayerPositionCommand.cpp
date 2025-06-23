#include "Commands/Game/PlayerPositionCommand.hpp"
#include "Interfaces/IGameState.hpp"
#include "Core/Types.hpp"
#include <iostream>

namespace zappy::commands {
    PlayerPositionCommand::PlayerPositionCommand(core::PlayerId id, int x, int y, core::Direction orientation)
        : BaseCommand("ppo"), player_id_(id), orientation_(orientation) {
        position_ = {static_cast<float>(x), 0.0f, static_cast<float>(y)};
    }
    
    void PlayerPositionCommand::execute(interfaces::IGameState& game_state, interfaces::IRenderer& ) {
        // Récupérer le joueur existant
        auto player_opt = game_state.get_player(player_id_);
        if (player_opt.has_value()) {
            // Mettre à jour sa position et orientation
            interfaces::Player updated_player = player_opt.value();
            updated_player.position = position_;
            updated_player.orientation = orientation_;
            
            std::cout << "DEBUG: Updating player " << player_id_ 
                      << " position to (" << position_.x << ", " 
                      << position_.y << ", " << position_.z 
                      << ") orientation: " << static_cast<int>(orientation_) << std::endl;
            
            game_state.update_player(player_id_, updated_player);
        } else {
            std::cout << "WARNING: Player " << player_id_ << " not found for position update" << std::endl;
        }
    }
}
