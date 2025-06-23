#include "Commands/Game/PlayerInventoryCommand.hpp"
#include "Interfaces/IGameState.hpp"
#include "Core/Types.hpp"
#include <iostream>

namespace zappy::commands {
    PlayerInventoryCommand::PlayerInventoryCommand(core::PlayerId id, int x, int y, const std::array<int, 7>& inventory)
        : BaseCommand("pin"), player_id_(id), x_(x), y_(y), inventory_(inventory) {
    }
    
    void PlayerInventoryCommand::execute(interfaces::IGameState& game_state, interfaces::IRenderer& ) {
        auto player_opt = game_state.get_player(player_id_);
        if (player_opt.has_value()) {
            interfaces::Player updated_player = player_opt.value();
            updated_player.inventory = inventory_;
            updated_player.position = {static_cast<float>(x_), 0.0f, static_cast<float>(y_)};
            
            // Debug output commented for performance
            // std::cout << "DEBUG: Updating player " << player_id_ 
            //           << " inventory at position (" << x_ << ", " << y_ << ")" << std::endl;
            // std::cout << "DEBUG: Inventory: [";
            // for (size_t i = 0; i < inventory_.size(); ++i) {
            //     std::cout << inventory_[i];
            //     if (i < inventory_.size() - 1) std::cout << ", ";
            // }
            // std::cout << "]" << std::endl;
            
            game_state.update_player(player_id_, updated_player);
        } else {
            std::cout << "WARNING: Player " << player_id_ << " not found for inventory update" << std::endl;
        }
    }
}
