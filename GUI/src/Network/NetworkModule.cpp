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
            
            
            tcp_client_->set_message_callback(
                [this](const std::string& message) { 
                    on_message_received(message); 
                }
            );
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
        return tcp_client_->get_next_message();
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
        std::cout << "NetworkModule: Sending GRAPHIC mode request" << std::endl;
        return send_command("GRAPHIC");
    }
    
    bool NetworkModule::send_team_names_request() {
        std::cout << "NetworkModule: Sending team names request" << std::endl;
        return send_command("tna");
    }
    
    void NetworkModule::start_listening() {
        tcp_client_->start_listening();
    }
    
    void NetworkModule::stop_listening() {
        tcp_client_->stop_listening();
    }
    
    void NetworkModule::on_message_received(const std::string& message) {
        messages_received_count_++;
        std::cout << "NetworkModule: Message received: " << message << std::endl;
    }
} 