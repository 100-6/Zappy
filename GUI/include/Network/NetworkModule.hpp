#pragma once


#include "Network/TcpClient.hpp"
#include "Interfaces/INetworkClient.hpp"
#include "Core/Types.hpp"
#include <memory>
#include <string>
#include <queue>
#include <functional>

namespace zappy::network {
    
    class NetworkModule {
    public:
        NetworkModule();
        ~NetworkModule() = default;
        
        
        bool connect(const std::string& host, int port);
        void disconnect();
        
        
        bool has_messages() const;
        std::optional<std::string> get_next_message();
        void set_message_callback(interfaces::MessageCallback callback);
        
        
        bool send_command(const std::string& command);
        bool send_graphic_mode_request();
        bool send_team_names_request();
        bool send_time_unit_request();
        bool send_time_unit_modification(int time);
        bool send_map_content_request();
        bool send_tile_content_request(int x, int y);
        bool send_player_inventory_request(core::PlayerId player_id);
        
        
        void start_listening();
        void stop_listening();
        
        
        bool is_connected() const { return is_connected_; }
        size_t get_messages_received_count() const { return messages_received_count_; }
        size_t get_messages_sent_count() const { return messages_sent_count_; }
        
    private:
        std::unique_ptr<interfaces::INetworkClient> tcp_client_;
        bool is_connected_;
        size_t messages_received_count_;
        size_t messages_sent_count_;
    };
} 