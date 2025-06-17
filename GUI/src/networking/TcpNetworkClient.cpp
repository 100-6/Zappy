#include "networking/TcpNetworkClient.hpp"
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cstring>
#include <iostream>
#include <algorithm>

namespace zappy::networking {
    TcpNetworkClient::TcpNetworkClient() = default;
    
    TcpNetworkClient::~TcpNetworkClient() {
        stop_listening();
        disconnect();
    }
    
    bool TcpNetworkClient::connect(const std::string& host, int port) {
        if (status_ != ConnectionStatus::DISCONNECTED) {
            return false;
        }
        
        status_ = ConnectionStatus::CONNECTING;
        
        if (!create_socket()) {
            status_ = ConnectionStatus::ERROR;
            return false;
        }
        
        if (!connect_to_server(host, port)) {
            close_socket();
            status_ = ConnectionStatus::ERROR;
            return false;
        }
        
        status_ = ConnectionStatus::CONNECTED;
        return true;
    }
    
    void TcpNetworkClient::disconnect() {
        if (status_ == ConnectionStatus::DISCONNECTED) {
            return;
        }
        
        stop_listening();
        close_socket();
        status_ = ConnectionStatus::DISCONNECTED;
    }
    
    bool TcpNetworkClient::send_message(const std::string& message) {
        if (status_ != ConnectionStatus::CONNECTED || socket_fd_ < 0) {
            return false;
        }
        
        std::string formatted_message = message + "\n";
        ssize_t sent = send(socket_fd_, formatted_message.c_str(), formatted_message.length(), 0);
        return sent > 0;
    }
    
    bool TcpNetworkClient::has_pending_messages() const {
        std::lock_guard<std::mutex> lock(message_queue_mutex_);
        return !message_queue_.empty();
    }
    
    std::optional<std::string> TcpNetworkClient::get_next_message() {
        std::lock_guard<std::mutex> lock(message_queue_mutex_);
        if (message_queue_.empty()) {
            return std::nullopt;
        }
        
        std::string message = std::move(message_queue_.front());
        message_queue_.pop();
        return message;
    }
    
    ConnectionStatus TcpNetworkClient::get_status() const {
        return status_;
    }
    
    void TcpNetworkClient::start_listening() {
        if (running_ || status_ != ConnectionStatus::CONNECTED) {
            return;
        }
        
        running_ = true;
        network_thread_ = std::thread(&TcpNetworkClient::network_loop, this);
    }
    
    void TcpNetworkClient::stop_listening() {
        running_ = false;
        if (network_thread_.joinable()) {
            network_thread_.join();
        }
    }
    
    void TcpNetworkClient::network_loop() {
        if (!send_graphic_command()) {
            status_ = ConnectionStatus::ERROR;
            running_ = false;
            return;
        }
        
        std::string buffer;
        buffer.reserve(BUFFER_SIZE * 2); // Pré-allocation pour éviter les réallocations
        
        while (running_) {
            char temp_buffer[BUFFER_SIZE] = {0};
            ssize_t bytes_received = recv(socket_fd_, temp_buffer, BUFFER_SIZE - 1, 0);
            
            if (bytes_received <= 0) {
                if (bytes_received < 0 && running_) {
                    status_ = ConnectionStatus::ERROR;
                }
                running_ = false;
                break;
            }
            
            temp_buffer[bytes_received] = '\0';
            buffer += temp_buffer;
            process_complete_lines(buffer);
        }
    }
    
    void TcpNetworkClient::process_complete_lines(std::string& buffer) {
        size_t pos = 0;
        while ((pos = buffer.find('\n')) != std::string::npos) {
            std::string line = buffer.substr(0, pos);
            line = clean_line(line);
            
            if (!line.empty()) {
                std::lock_guard<std::mutex> lock(message_queue_mutex_);
                message_queue_.push(std::move(line));
                message_available_cv_.notify_one();
            }
            
            buffer.erase(0, pos + 1);
        }
    }
    
    std::string TcpNetworkClient::clean_line(const std::string& line) const {
        std::string cleaned = line;
        
        // Supprimer les caractères de fin de ligne
        cleaned.erase(std::remove(cleaned.begin(), cleaned.end(), '\r'), cleaned.end());
        cleaned.erase(std::remove(cleaned.begin(), cleaned.end(), '\n'), cleaned.end());
        
        // Trim les espaces en début et fin
        cleaned.erase(cleaned.begin(), std::find_if(cleaned.begin(), cleaned.end(),
            [](unsigned char ch) { return !std::isspace(ch); }));
        cleaned.erase(std::find_if(cleaned.rbegin(), cleaned.rend(),
            [](unsigned char ch) { return !std::isspace(ch); }).base(), cleaned.end());
        
        return cleaned;
    }
    
    bool TcpNetworkClient::send_graphic_command() {
        return send_message("GRAPHIC");
    }
    
    bool TcpNetworkClient::create_socket() {
        socket_fd_ = socket(AF_INET, SOCK_STREAM, 0);
        return socket_fd_ >= 0;
    }
    
    bool TcpNetworkClient::connect_to_server(const std::string& host, int port) {
        sockaddr_in server_address{};
        server_address.sin_family = AF_INET;
        server_address.sin_port = htons(static_cast<uint16_t>(port));
        
        if (inet_pton(AF_INET, host.c_str(), &server_address.sin_addr) <= 0) {
            return false;
        }
        
        return ::connect(socket_fd_, reinterpret_cast<struct sockaddr*>(&server_address), 
                        sizeof(server_address)) == 0;
    }
    
    void TcpNetworkClient::close_socket() {
        if (socket_fd_ >= 0) {
            shutdown(socket_fd_, SHUT_RDWR);
            close(socket_fd_);
            socket_fd_ = -1;
        }
    }
} 