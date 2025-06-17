#include "core/ZappyApplication.hpp"
#include <iostream>
#include <stdexcept>

namespace zappy::core {
    ZappyApplication::ZappyApplication(
        networking::NetworkClientPtr network_client,
        rendering::RendererPtr renderer,
        CommandFactoryPtr command_factory
    ) : network_client_(std::move(network_client)),
        renderer_(std::move(renderer)),
        command_factory_(std::move(command_factory)) {
        
        if (!network_client_ || !renderer_ || !command_factory_) {
            throw std::invalid_argument("All dependencies must be provided");
        }
    }
    
    bool ZappyApplication::initialize() {
        if (initialized_) {
            return false;
        }
        
        if (!config_.has_value()) {
            std::cerr << "Application | Configuration not set" << std::endl;
            return false;
        }
        
        if (!initialize_rendering_system()) {
            std::cerr << "Application | Failed to initialize rendering system" << std::endl;
            return false;
        }
        
        if (!initialize_network_connection()) {
            std::cerr << "Application | Failed to initialize network connection" << std::endl;
            return false;
        }
        
        initialized_ = true;
        std::cout << "Application | Initialized successfully" << std::endl;
        return true;
    }
    
    void ZappyApplication::run() {
        if (!initialized_) {
            std::cerr << "Application | Not initialized" << std::endl;
            return;
        }
        
        std::cout << "Application | Starting main loop" << std::endl;
        
        while (!renderer_->should_close()) {
            // Traiter les messages réseau
            process_network_messages();
            
            // Vérifier l'état de la connexion
            if (!check_connection_status()) {
                std::cerr << "Application | Network connection lost" << std::endl;
                break;
            }
            
            // Mettre à jour le rendu
            update_rendering();
        }
        
        std::cout << "Application | Main loop ended" << std::endl;
    }
    
    void ZappyApplication::shutdown() {
        if (!initialized_) {
            return;
        }
        
        std::cout << "Application | Shutting down..." << std::endl;
        
        if (network_client_) {
            network_client_->stop_listening();
            network_client_->disconnect();
        }
        
        if (renderer_) {
            renderer_->shutdown();
        }
        
        initialized_ = false;
        network_connected_ = false;
        rendering_initialized_ = false;
        
        std::cout << "Application | Shutdown complete" << std::endl;
    }
    
    bool ZappyApplication::configure(const utils::ApplicationConfig& config) {
        if (initialized_) {
            return false;
        }
        
        config_ = config;
        std::cout << "Application | Configured with host: " << config.host 
                  << ", port: " << config.port << std::endl;
        return true;
    }
    
    void ZappyApplication::process_network_messages() {
        if (!network_client_ || !command_factory_) {
            return;
        }
        
        while (network_client_->has_pending_messages()) {
            auto message_opt = network_client_->get_next_message();
            if (!message_opt.has_value()) {
                continue;
            }
            
            const std::string& message = message_opt.value();
            std::cout << "Application | Received: " << message << std::endl;
            
            auto command = command_factory_->create_command(message);
            if (command.has_value()) {
                execute_command(std::move(command.value()));
            }
        }
    }
    
    void ZappyApplication::execute_command(CommandPtr command) {
        if (!command || !renderer_) {
            return;
        }
        
        try {
            if (command->is_valid()) {
                std::cout << "Application | Executing command: " << command->get_type() << std::endl;
                command->execute(*renderer_);
            } else {
                std::cerr << "Application | Invalid command: " << command->get_type() << std::endl;
            }
        } catch (const std::exception& e) {
            std::cerr << "Application | Command execution failed: " << e.what() << std::endl;
        }
    }
    
    void ZappyApplication::update_rendering() {
        if (!renderer_) {
            return;
        }
        
        renderer_->begin_frame();
        renderer_->draw_scene();
        renderer_->end_frame();
    }
    
    bool ZappyApplication::check_connection_status() const {
        if (!network_client_) {
            return false;
        }
        
        auto status = network_client_->get_status();
        return status == networking::ConnectionStatus::CONNECTED;
    }
    
    bool ZappyApplication::initialize_network_connection() {
        if (!network_client_ || !config_.has_value()) {
            return false;
        }
        
        std::cout << "Application | Connecting to " << config_->host 
                  << ":" << config_->port << std::endl;
        
        if (!network_client_->connect(config_->host, config_->port)) {
            return false;
        }
        
        network_client_->start_listening();
        network_connected_ = true;
        
        std::cout << "Application | Network connection established" << std::endl;
        return true;
    }
    
    bool ZappyApplication::initialize_rendering_system() {
        if (!renderer_) {
            return false;
        }
        
        rendering::RendererConfig render_config{};
        render_config.screen_width = DEFAULT_WINDOW_WIDTH;
        render_config.screen_height = DEFAULT_WINDOW_HEIGHT;
        render_config.title = WINDOW_TITLE;
        render_config.target_fps = TARGET_FPS;
        
        if (!renderer_->initialize(render_config)) {
            return false;
        }
        
        rendering_initialized_ = true;
        std::cout << "Application | Rendering system initialized" << std::endl;
        return true;
    }
} 