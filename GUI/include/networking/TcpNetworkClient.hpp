#pragma once

#include "networking/INetworkClient.hpp"
#include <thread>
#include <mutex>
#include <condition_variable>
#include <atomic>
#include <queue>
#include <string>

namespace zappy::networking {
    /// Implémentation TCP du client réseau
    class TcpNetworkClient final : public INetworkClient {
    public:
        TcpNetworkClient();
        ~TcpNetworkClient() override;
        
        // INetworkClient interface
        bool connect(const std::string& host, int port) override;
        void disconnect() override;
        bool send_message(const std::string& message) override;
        bool has_pending_messages() const override;
        std::optional<std::string> get_next_message() override;
        ConnectionStatus get_status() const override;
        void start_listening() override;
        void stop_listening() override;
        
    private:
        /// Boucle d'écoute réseau
        void network_loop();
        
        /// Traite les lignes complètes du buffer
        void process_complete_lines(std::string& buffer);
        
        /// Nettoie une ligne reçue
        std::string clean_line(const std::string& line) const;
        
        /// Envoie la commande GRAPHIC
        bool send_graphic_command();
        
        /// Crée le socket
        bool create_socket();
        
        /// Se connecte au serveur
        bool connect_to_server(const std::string& host, int port);
        
        /// Ferme le socket proprement
        void close_socket();
        
        // État de connexion
        int socket_fd_{-1};
        std::atomic<ConnectionStatus> status_{ConnectionStatus::DISCONNECTED};
        
        // Threading
        std::thread network_thread_;
        std::atomic<bool> running_{false};
        
        // Queue de messages thread-safe
        mutable std::mutex message_queue_mutex_;
        std::queue<std::string> message_queue_;
        std::condition_variable message_available_cv_;
        
        // Constantes
        static constexpr size_t BUFFER_SIZE = 1024;
        static constexpr const char* GRAPHIC_COMMAND = "GRAPHIC\n";
    };
} 