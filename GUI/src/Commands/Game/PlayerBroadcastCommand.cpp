#include "Commands/Game/PlayerBroadcastCommand.hpp"
#include "Graphics/RaylibRenderer.hpp"
#include <iostream>

namespace zappy::commands {
    PlayerBroadcastCommand::PlayerBroadcastCommand(core::PlayerId player_id, const std::string& message)
        : BaseCommand("pbc"), player_id_(player_id), message_(message) {
    }
    
    void PlayerBroadcastCommand::execute(interfaces::IGameState& game_state, interfaces::IRenderer& renderer) {
        
        auto player_opt = game_state.get_player(player_id_);
        if (player_opt.has_value()) {
            
            if (auto* raylib_renderer = dynamic_cast<graphics::RaylibRenderer*>(&renderer)) {
                
                raylib_renderer->add_broadcast_effect(player_id_, message_);
            }
            
            std::cout << "🔊 Broadcast du joueur #" << player_id_ 
                      << " (" << player_opt.value().team << "): " << message_ << std::endl;
        } else {
            std::cout << "WARNING: Player " << player_id_ << " not found for broadcast" << std::endl;
        }
    }
} 