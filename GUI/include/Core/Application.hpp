#pragma once
#include "Interfaces/IRenderer.hpp"
#include "Interfaces/IGameState.hpp"
#include "Network/NetworkModule.hpp"
#include "Commands/CommandModule.hpp"
#include <memory>
#include <chrono>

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
        void request_map_content_if_needed();
        
        
        std::unique_ptr<interfaces::IRenderer> renderer_;
        std::unique_ptr<network::NetworkModule> network_module_;
        std::unique_ptr<commands::CommandModule> command_module_;
        std::unique_ptr<interfaces::IGameState> game_state_;
        
        bool initialized_;
        bool running_;
        
        
        std::chrono::steady_clock::time_point last_map_request_;
        static constexpr std::chrono::seconds MAP_REFRESH_INTERVAL{10};
    };
}