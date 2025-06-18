#pragma once
#include <string>

namespace zappy::interfaces {
    class IGameState;
    class IRenderer;
    
    class ICommand {
    public:
        virtual ~ICommand() = default;
        virtual void execute(IGameState& game_state, IRenderer& renderer) = 0;
        virtual std::string get_command_type() const = 0;
    };
}
