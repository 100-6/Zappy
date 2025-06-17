#pragma once

#include "networking/INetworkClient.hpp"
#include "rendering/IRenderer.hpp"
#include "utils/IArgumentParser.hpp"
#include "core/ICommand.hpp"
#include <functional>
#include <unordered_map>
#include <vector>

namespace zappy::factories {
    /// Factory pour créer des clients réseau TCP
    class TcpNetworkClientFactory final : public networking::INetworkClientFactory {
    public:
        networking::NetworkClientPtr create_client() override;
    };
    
    /// Factory pour créer des renderers Raylib
    class RaylibRendererFactory final : public rendering::IRendererFactory {
    public:
        rendering::RendererPtr create_renderer() override;
    };
    
    /// Factory pour créer des parsers d'arguments
    class ArgumentParserFactory final : public utils::IArgumentParserFactory {
    public:
        utils::ArgumentParserPtr create_parser() override;
    };
    
    /// Factory pour créer des commandes
    class CommandFactoryImpl final : public core::ICommandFactory {
    public:
        CommandFactoryImpl();
        
        std::optional<core::CommandPtr> create_command(const std::string& message) override;
        void register_command_type(const std::string& type) override;
        
    private:
        using CommandCreator = std::function<std::optional<core::CommandPtr>(const std::string&)>;
        using CommandRegistry = std::unordered_map<std::string, CommandCreator>;
        
        std::vector<std::string> parse_tokens(const std::string& message) const;
        std::optional<core::CommandPtr> create_msz_command(const std::string& message) const;
        void initialize_default_commands();
        
        CommandRegistry command_registry_;
    };
} 