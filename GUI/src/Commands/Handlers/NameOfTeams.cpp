#include "Commands/Handlers/NameOfTeams.hpp"
#include "Interfaces/IGameState.hpp"

namespace zappy::commands {
    NameOfTeams::NameOfTeams(std::string team_name)
        : BaseCommand("tna"), _team_name(std::move(team_name)) {}
    
    void NameOfTeams::execute(interfaces::IGameState& game_state, interfaces::IRenderer& ) {
        game_state.add_team_name(_team_name);
        std::cout << "Team name received: " << _team_name << std::endl;
    }
} 