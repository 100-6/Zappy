#pragma once
#include "Core/Types.hpp"
#include "ICommand.hpp"

namespace zappy::interfaces {
    class ICommandFactory {
    public:
        virtual ~ICommandFactory() = default;
        virtual std::unique_ptr<ICommand> create_command(const std::string& message) = 0;
    };
}