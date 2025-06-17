#pragma once

#include "core/IApplication.hpp"
#include "core/ICommand.hpp"
#include "networking/INetworkClient.hpp"
#include "rendering/IRenderer.hpp"
#include "utils/IArgumentParser.hpp"
#include <memory>
#include <optional>

namespace zappy::core {
    /// Application principale du client Zappy GUI
    class ZappyApplication final : public IApplication {
    public:
        /// Constructeur avec injection de dépendances
        ZappyApplication(
            networking::NetworkClientPtr network_client,
            rendering::RendererPtr renderer,
            CommandFactoryPtr command_factory
        );
        
        ~ZappyApplication() override = default;
        
        // IApplication interface
        bool initialize() override;
        void run() override;
        void shutdown() override;
        
        /// Configure l'application avec les paramètres
        bool configure(const utils::ApplicationConfig& config);
        
    private:
        /// Traite les messages réseau
        void process_network_messages();
        
        /// Exécute une commande
        void execute_command(CommandPtr command);
        
        /// Met à jour le rendu
        void update_rendering();
        
        /// Vérifie l'état de la connexion
        bool check_connection_status() const;
        
        /// Initialise la connexion réseau
        bool initialize_network_connection();
        
        /// Initialise le système de rendu
        bool initialize_rendering_system();
        
        // Dépendances injectées
        networking::NetworkClientPtr network_client_;
        rendering::RendererPtr renderer_;
        CommandFactoryPtr command_factory_;
        
        // Configuration
        std::optional<utils::ApplicationConfig> config_;
        
        // État de l'application
        bool initialized_{false};
        bool network_connected_{false};
        bool rendering_initialized_{false};
        
        // Constantes
        static constexpr const char* WINDOW_TITLE = "Zappy 3D GUI";
        static constexpr int DEFAULT_WINDOW_WIDTH = 800;
        static constexpr int DEFAULT_WINDOW_HEIGHT = 600;
        static constexpr float TARGET_FPS = 60.0f;
    };
} 