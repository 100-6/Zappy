#ifndef ICOMMAND_HPP_
#define ICOMMAND_HPP_

#include <memory>

namespace Zappy {
    class Gui;
    class Renderer;
}

class ICommand {
public:
    virtual ~ICommand() = default;
    virtual void execute(Zappy::Gui &gui, Zappy::Renderer &renderer) = 0;
};

#endif