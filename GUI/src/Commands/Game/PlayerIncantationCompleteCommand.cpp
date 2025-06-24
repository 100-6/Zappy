#include "Commands/Game/PlayerIncantationCompleteCommand.hpp"
#include "Interfaces/IGameState.hpp"
#include "Core/Types.hpp"
#include <iostream>

namespace zappy::commands {
    PlayerIncantationCompleteCommand::PlayerIncantationCompleteCommand(int x, int y, int level, const std::vector<core::PlayerId>& player_ids)
        : BaseCommand("pic"), x_(x), y_(y), level_(level), player_ids_(player_ids) {
    }
    
    void PlayerIncantationCompleteCommand::execute(interfaces::IGameState& game_state, interfaces::IRenderer& renderer) {
        std::cout << "DEBUG: Incantation terminée à la position (" << x_ << ", " << y_ 
                  << ") pour le niveau " << level_ << std::endl;
        
        
        renderer.add_level_up_effect(x_, y_);
        
        
        for (core::PlayerId player_id : player_ids_) {
            auto player_opt = game_state.get_player(player_id);
            if (player_opt.has_value()) {
                interfaces::Player updated_player = player_opt.value();
                int old_level = updated_player.level;
                updated_player.level = level_;
                
                std::cout << "DEBUG: Joueur " << player_id 
                          << " monte du niveau " << old_level << " au niveau " << level_ << std::endl;
                
                game_state.update_player(player_id, updated_player);
            } else {
                std::cout << "WARNING: Joueur " << player_id << " non trouvé pour la montée de niveau" << std::endl;
            }
        }
        
        std::cout << "DEBUG: Effet d'anneau magique déclenché à (" << x_ << ", " << y_ << ")" << std::endl;
    }
} 