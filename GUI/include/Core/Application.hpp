#pragma once
#include "Interfaces/IRenderer.hpp"
#include "Interfaces/IGameState.hpp"
#include "Network/NetworkModule.hpp"
#include "Commands/CommandModule.hpp"
#include <memory>

namespace zappy::core {
    class Application {
    public:
        Application();
        ~Application() = default;
        
        bool initialize(const std::string& host, int port);
        int run();
        void shutdown();
        
    private:
        void process_messages();
        void on_message_received(const std::string& message);
        
        
        std::unique_ptr<interfaces::IRenderer> renderer_;
        std::unique_ptr<network::NetworkModule> network_module_;
        std::unique_ptr<commands::CommandModule> command_module_;
        std::unique_ptr<interfaces::IGameState> game_state_;
        
        bool initialized_;
        bool running_;
    };
}