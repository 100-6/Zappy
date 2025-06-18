#include "Network/TcpClient.hpp"
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cstring>
#include <iostream>
#include <chrono>
#include <thread>

namespace zappy::network {
    TcpClient::TcpClient() : socket_fd_(-1), is_running_(false) {}
    
    TcpClient::~TcpClient() {
        disconnect();
    }
    
    bool TcpClient::connect(const std::string& host, int port) {
        socket_fd_ = socket(AF_INET, SOCK_STREAM, 0);
        if (socket_fd_ < 0) {
            std::cerr << "Error creating socket\n";
            return false;
        }
        
        sockaddr_in server_addr{};
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(port);
        server_addr.sin_addr.s_addr = inet_addr(host.c_str());
        
        if (::connect(socket_fd_, reinterpret_cast<sockaddr*>(&server_addr), sizeof(server_addr)) < 0) {
            std::cerr << "Error connecting to server\n";
            close(socket_fd_);
            return false;
        }
        
        return true;
    }
    
    void TcpClient::disconnect() {
        if (socket_fd_ < 0) {
            return; 
        }
        
        stop_listening();
        
            shutdown(socket_fd_, SHUT_RDWR);
            close(socket_fd_);
            socket_fd_ = -1;
    }
    
    void TcpClient::start_listening() {
        if (!is_running_.exchange(true)) {
            network_thread_ = std::thread(&TcpClient::network_loop, this);
        }
    }
    
    void TcpClient::stop_listening() {
        is_running_ = false;
        
        
        if (socket_fd_ >= 0) {
            shutdown(socket_fd_, SHUT_RD); 
        }
        
        if (network_thread_.joinable()) {
            network_thread_.join();
        }
    }
    
    bool TcpClient::has_messages() const {
        std::lock_guard<std::mutex> lock(message_mutex_);
        return !message_queue_.empty();
    }
    
    std::optional<std::string> TcpClient::get_next_message() {
        std::lock_guard<std::mutex> lock(message_mutex_);
        if (message_queue_.empty()) {
            return std::nullopt;
        }
        
        auto message = message_queue_.front();
        message_queue_.pop();
        return message;
    }
    
    void TcpClient::set_message_callback(interfaces::MessageCallback callback) {
        message_callback_ = std::move(callback);
    }
    
    bool TcpClient::send_command(const std::string& command) {
        if (socket_fd_ < 0) {
            return false;
        }
        
        std::string full_command = command;
        if (!full_command.empty() && full_command.back() != '\n') {
            full_command += '\n';
        }
        
        return send(socket_fd_, full_command.c_str(), full_command.length(), 0) >= 0;
    }
    
    bool TcpClient::send_graphic_command() {
        return send_command("GRAPHIC");
    }
    
    void TcpClient::network_loop() {
        if (!send_graphic_command()) {
            is_running_ = false;
            return;
        }
        
        
        std::this_thread::sleep_for(std::chrono::milliseconds(100)); 
        if (!send_command("tna")) {
            std::cout << "Warning: Failed to send tna command" << std::endl;
        }
        
        std::string buffer;
        char temp_buffer[1024];
        
        while (is_running_) {
            ssize_t bytes_received = recv(socket_fd_, temp_buffer, sizeof(temp_buffer) - 1, 0);
            if (bytes_received <= 0) {
                is_running_ = false;
                break;
            }
            
            temp_buffer[bytes_received] = '\0';
            buffer += temp_buffer;
            process_buffer(buffer);
        }
    }
    
    void TcpClient::process_buffer(std::string& buffer) {
        size_t pos = 0;
        while ((pos = buffer.find('\n')) != std::string::npos) {
            std::string line = buffer.substr(0, pos);
            line = clean_line(line);
            
            if (!line.empty()) {
                {
                    std::lock_guard<std::mutex> lock(message_mutex_);
                    message_queue_.push(line);
                }
                message_cv_.notify_one();
                
                if (message_callback_) {
                    message_callback_(line);
                }
            }
            
            buffer.erase(0, pos + 1);
        }
    }
    
    std::string TcpClient::clean_line(const std::string& line) {
        std::string cleaned = line;
        if (!cleaned.empty() && cleaned.back() == '\r') {
            cleaned.pop_back();
        }
        return cleaned;
    }
}
