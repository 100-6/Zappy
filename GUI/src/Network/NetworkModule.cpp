#include "Network/NetworkModule.hpp"
#include <iostream>

namespace zappy::network {
    NetworkModule::NetworkModule() 
        : is_connected_(false), messages_received_count_(0), messages_sent_count_(0) {
        tcp_client_ = std::make_unique<TcpClient>();
    }
    
    bool NetworkModule::connect(const std::string& host, int port) {
        bool success = tcp_client_->connect(host, port);
        if (success) {
            is_connected_ = true;
            
            

        }
        return success;
    }
    
    void NetworkModule::disconnect() {
        if (is_connected_) {
            tcp_client_->disconnect();
            is_connected_ = false;
        }
    }
    
    bool NetworkModule::has_messages() const {
        return tcp_client_->has_messages();
    }
    
    std::optional<std::string> NetworkModule::get_next_message() {
        auto message = tcp_client_->get_next_message();
        
        if (message) {
            messages_received_count_++;
        }
        return message;
    }
    
    void NetworkModule::set_message_callback(interfaces::MessageCallback callback) {
        tcp_client_->set_message_callback(std::move(callback));
    }
    
    bool NetworkModule::send_command(const std::string& command) {
        bool success = tcp_client_->send_command(command);
        if (success) {
            messages_sent_count_++;
        }
        return success;
    }
    
    bool NetworkModule::send_graphic_mode_request() {
        
        return send_command("GRAPHIC");
    }
    
    bool NetworkModule::send_team_names_request() {
        
        return send_command("tna");
    }

    bool NetworkModule::send_time_unit_request() {
        
        return send_command("sgt");
    }
    
    bool NetworkModule::send_time_unit_modification(int time) {
        
        return send_command("sst " + std::to_string(time));
    }
    
    bool NetworkModule::send_map_content_request() {
        
        return send_command("mct");
    }
    
    bool NetworkModule::send_tile_content_request(int x, int y) {
        
        return send_command("bct " + std::to_string(x) + " " + std::to_string(y));
    }
    
    bool NetworkModule::send_player_inventory_request(core::PlayerId player_id) {
        
        return send_command("pin #" + std::to_string(player_id));
    }
    
    void NetworkModule::start_listening() {
        tcp_client_->start_listening();
    }
    
    void NetworkModule::stop_listening() {
        tcp_client_->stop_listening();
    }
    

} 