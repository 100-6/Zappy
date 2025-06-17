#pragma once

#include "core/ICommand.hpp"
#include <string>
#include <functional>
#include <unordered_map>
#include <memory>
#include <optional>

namespace zappy::commands {
    /// Factory concrète pour créer des commandes
    class CommandFactory final : public core::ICommandFactory {
    public:
        CommandFactory();
        
        // ICommandFactory interface
        std::optional<core::CommandPtr> create_command(const std::string& message) override;
        void register_command_type(const std::string& type) override;
        
    private:
        using CommandCreator = std::function<std::optional<core::CommandPtr>(const std::string&)>;
        using CommandRegistry = std::unordered_map<std::string, CommandCreator>;
        
        /// Parse un message en tokens
        std::vector<std::string> parse_tokens(const std::string& message) const;
        
        /// Valide un token
        bool is_valid_token(const std::string& token) const;
        
        /// Crée une commande MSZ
        std::optional<core::CommandPtr> create_msz_command(const std::string& message) const;
        
        /// Registre des créateurs de commandes
        CommandRegistry command_registry_;
        
        /// Initialise le registre par défaut
        void initialize_default_commands();
    };
} 