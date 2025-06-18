#pragma once
#include "Interfaces/INetworkClient.hpp"
#include <thread>
#include <mutex>
#include <atomic>
#include <condition_variable>

namespace zappy::network {
    class TcpClient : public interfaces::INetworkClient {
    public:
        TcpClient();
        ~TcpClient() override;
        
        bool connect(const std::string& host, int port) override;
        void disconnect() override;
        void start_listening() override;
        void stop_listening() override;
        
        bool has_messages() const override;
        std::optional<std::string> get_next_message() override;
        void set_message_callback(interfaces::MessageCallback callback) override;
        
        bool send_command(const std::string& command) override;
        
    private:
        void network_loop();
        void process_buffer(std::string& buffer);
        std::string clean_line(const std::string& line);
        bool send_graphic_command();
        
        int socket_fd_;
        std::atomic<bool> is_running_;
        std::thread network_thread_;
        
        mutable std::mutex message_mutex_;
        std::queue<std::string> message_queue_;
        std::condition_variable message_cv_;
        
        interfaces::MessageCallback message_callback_;
    };
}