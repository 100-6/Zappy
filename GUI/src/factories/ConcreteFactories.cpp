#include "factories/ConcreteFactories.hpp"
#include "networking/TcpNetworkClient.hpp"
#include "rendering/RaylibRenderer.hpp"
#include "utils/ArgumentParser.hpp"
#include "commands/MszCommand.hpp"
#include <sstream>
#include <algorithm>
#include <functional>

namespace zappy::factories {
    // TcpNetworkClientFactory
    networking::NetworkClientPtr TcpNetworkClientFactory::create_client() {
        return std::make_unique<networking::TcpNetworkClient>();
    }
    
    // RaylibRendererFactory
    rendering::RendererPtr RaylibRendererFactory::create_renderer() {
        return std::make_unique<rendering::RaylibRenderer>();
    }
    
    // ArgumentParserFactory
    utils::ArgumentParserPtr ArgumentParserFactory::create_parser() {
        return std::make_unique<utils::ArgumentParser>();
    }
    
    // CommandFactoryImpl
    CommandFactoryImpl::CommandFactoryImpl() {
        initialize_default_commands();
    }
    
    std::optional<core::CommandPtr> CommandFactoryImpl::create_command(const std::string& message) {
        if (message.empty()) {
            return std::nullopt;
        }
        
        auto tokens = parse_tokens(message);
        if (tokens.empty()) {
            return std::nullopt;
        }
        
        const std::string& command_type = tokens[0];
        auto it = command_registry_.find(command_type);
        if (it == command_registry_.end()) {
            return std::nullopt;
        }
        
        return it->second(message);
    }
    
    void CommandFactoryImpl::register_command_type(const std::string& type) {
        // Pour l'extensibilité future
        // Cette méthode pourrait permettre l'enregistrement dynamique de commandes
        (void)type; // Éviter l'avertissement unused parameter
    }
    
    std::vector<std::string> CommandFactoryImpl::parse_tokens(const std::string& message) const {
        std::vector<std::string> tokens;
        std::istringstream iss(message);
        std::string token;
        
        while (iss >> token && !token.empty()) {
            // Validation basique du token
            if (std::all_of(token.begin(), token.end(), 
                [](unsigned char c) { return std::isalnum(c) || c == '_' || c == '-'; })) {
                tokens.push_back(token);
            }
        }
        
        return tokens;
    }
    
    std::optional<core::CommandPtr> CommandFactoryImpl::create_msz_command(const std::string& message) const {
        auto tokens = parse_tokens(message);
        if (tokens.size() != 3) {
            return std::nullopt;
        }
        
        try {
            int width = std::stoi(tokens[1]);
            int height = std::stoi(tokens[2]);
            
            // La validation est faite dans le constructeur de MszCommand
            return std::make_unique<commands::MszCommand>(width, height);
        } catch (const std::exception&) {
            return std::nullopt;
        }
    }
    
    void CommandFactoryImpl::initialize_default_commands() {
        command_registry_[commands::MszCommand::TYPE] = 
            [this](const std::string& message) { return create_msz_command(message); };
    }
} 