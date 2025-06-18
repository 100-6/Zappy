#pragma once
#include "Core/Types.hpp"
#include <functional>

namespace zappy::interfaces {
    using MessageCallback = std::function<void(const std::string&)>;
    
    class INetworkClient {
    public:
        virtual ~INetworkClient() = default;
        
        virtual bool connect(const std::string& host, int port) = 0;
        virtual void disconnect() = 0;
        virtual void start_listening() = 0;
        virtual void stop_listening() = 0;
        
        virtual bool has_messages() const = 0;
        virtual std::optional<std::string> get_next_message() = 0;
        virtual void set_message_callback(MessageCallback callback) = 0;
        
        virtual bool send_command(const std::string& command) = 0;
    };
}
