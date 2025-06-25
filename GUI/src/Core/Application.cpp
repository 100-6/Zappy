#include "Core/Application.hpp"
#include "Graphics/RaylibRenderer.hpp"
#include "Network/NetworkModule.hpp"
#include "Commands/CommandModule.hpp"
#include "Game/GameState.hpp"
#include <iostream>
#include <chrono>
#include <thread>

namespace zappy::core {
    Application::Application() : initialized_(false), running_(false) {}
    
    bool Application::initialize(const std::string& host, int port) {
        game_state_ = std::make_unique<game::GameState>();
        
        auto raylib_renderer = std::make_unique<graphics::RaylibRenderer>(game_state_.get());
        if (!raylib_renderer->initialize(1920, 1080, "Zappy 3D GUI")) {
            std::cerr << "Failed to initialize renderer\n";
            return false;
        }
        
        
        network_module_ = std::make_unique<network::NetworkModule>();
        if (!network_module_->connect(host, port)) {
            std::cerr << "Failed to connect to server\n";
            return false;
        }
        
        
        raylib_renderer->set_network_command_callback([this](const std::string& command) {
            network_module_->send_command(command);
        });
        
        raylib_renderer->set_player_inventory_request_callback([this](core::PlayerId player_id) {
            network_module_->send_player_inventory_request(player_id);
        });
        
        renderer_ = std::move(raylib_renderer);
        

        
        
        command_module_ = std::make_unique<commands::CommandModule>();
        
        network_module_->start_listening();        
        
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        if (!network_module_->send_team_names_request()) {
            std::cerr << "Warning: Failed to send team names request\n";
        }
        if (!network_module_->send_time_unit_request()) {
            std::cerr << "Warning: Failed to send time unit request\n";
        }
        
        last_map_request_ = std::chrono::steady_clock::now();
        
        initialized_ = true;
        return true;
    }
    
    int Application::run() {
        if (!initialized_) {
            std::cerr << "Application not initialized\n";
            return -1;
        }
        
        running_ = true;
        
        while (running_ && !renderer_->should_close() && game_state_->get_map_size().first == 0) {
            process_messages();
            renderer_->render_message("Waiting for server map data...");
        }
        
        std::cout << "Map data received, starting main loop..." << std::endl;
        
        while (running_ && !renderer_->should_close()) {
            process_messages();
            request_map_content_if_needed();
            
            renderer_->begin_frame();
            renderer_->render_scene();
            renderer_->end_frame();
        }
        
        std::cout << "DEBUG: Sortie de la boucle de rendu" << std::endl;
        
        
        shutdown();
        
        return 0;
    }

    
    void Application::shutdown() {
        if (!initialized_) {
            return; 
        }
        
        std::cout << "DEBUG: Début du shutdown..." << std::endl;
        
        running_ = false;
        
        if (network_module_) {
            std::cout << "DEBUG: Arrêt du module réseau..." << std::endl;
            network_module_->stop_listening();
            network_module_->disconnect();
            std::cout << "DEBUG: Module réseau arrêté" << std::endl;
        }
        
        if (renderer_) {
            std::cout << "DEBUG: Arrêt du renderer..." << std::endl;
            renderer_->shutdown();
            std::cout << "DEBUG: Renderer arrêté" << std::endl;
        }
        
        
        if (network_module_) {
            std::cout << "Statistics: " 
                      << network_module_->get_messages_received_count() << " messages received, "
                      << network_module_->get_messages_sent_count() << " messages sent" << std::endl;
        }
        
        if (command_module_) {
            std::cout << "Statistics: " 
                      << command_module_->get_processed_commands_count() << " commands processed" << std::endl;
        }
        
        std::cout << "DEBUG: Shutdown terminé" << std::endl;
        initialized_ = false;
    }
    
    void Application::process_messages() {
        while (network_module_->has_messages()) {
            auto message = network_module_->get_next_message();
            if (message) {
                auto command = command_module_->create_command(*message);
                if (command) {
                    command->execute(*game_state_, *renderer_);
                }
            }
        }
    }
    
    void Application::request_map_content_if_needed() {
        auto now = std::chrono::steady_clock::now();
        if (now - last_map_request_ >= MAP_REFRESH_INTERVAL) {
            if (network_module_->send_map_content_request()) {
                last_map_request_ = now;
                std::cout << "Automatic map content refresh requested" << std::endl;
            }
        }
    }
}
