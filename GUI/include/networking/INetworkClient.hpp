#pragma once

#include <string>
#include <functional>
#include <memory>
#include <optional>

namespace zappy::networking {
    enum class ConnectionStatus {
        DISCONNECTED,
        CONNECTING,
        CONNECTED,
        ERROR
    };
    
    /// Interface pour la gestion des connexions réseau
    class INetworkClient {
    public:
        virtual ~INetworkClient() = default;
        
        /// Connecte au serveur
        virtual bool connect(const std::string& host, int port) = 0;
        
        /// Déconnecte du serveur
        virtual void disconnect() = 0;
        
        /// Envoie un message
        virtual bool send_message(const std::string& message) = 0;
        
        /// Vérifie s'il y a des messages en attente
        virtual bool has_pending_messages() const = 0;
        
        /// Récupère le prochain message
        virtual std::optional<std::string> get_next_message() = 0;
        
        /// Retourne le statut de connexion
        virtual ConnectionStatus get_status() const = 0;
        
        /// Lance l'écoute en arrière-plan
        virtual void start_listening() = 0;
        
        /// Arrête l'écoute
        virtual void stop_listening() = 0;
    };
    
    using NetworkClientPtr = std::unique_ptr<INetworkClient>;
    
    /// Factory pour créer des clients réseau
    class INetworkClientFactory {
    public:
        virtual ~INetworkClientFactory() = default;
        
        /// Crée un client réseau
        virtual NetworkClientPtr create_client() = 0;
    };
    
    using NetworkClientFactoryPtr = std::unique_ptr<INetworkClientFactory>;
} 