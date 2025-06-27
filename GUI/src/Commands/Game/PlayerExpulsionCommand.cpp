#include "Commands/Game/PlayerExpulsionCommand.hpp"
#include "Graphics/RaylibRenderer.hpp"
#include <iostream>

namespace zappy::commands {
    PlayerExpulsionCommand::PlayerExpulsionCommand(core::PlayerId ejector_player_id)
        : BaseCommand("pex"), ejector_player_id_(ejector_player_id) {
    }

    void PlayerExpulsionCommand::execute(interfaces::IGameState& game_state, interfaces::IRenderer& renderer) {
        
        auto player_opt = game_state.get_player(ejector_player_id_);
        if (player_opt.has_value()) {
            
            if (auto* raylib_renderer = dynamic_cast<graphics::RaylibRenderer*>(&renderer)) {
                raylib_renderer->add_ejection_effect(ejector_player_id_);
            }
            
            std::cout << "Éjection par le joueur #" << ejector_player_id_ 
                      << " (" << player_opt.value().team << ")" << std::endl;
        } else {
            std::cout << "WARNING: Player " << ejector_player_id_ << " not found for expulsion" << std::endl;
        }
    }
} 