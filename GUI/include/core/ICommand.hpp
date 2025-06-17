#pragma once

#include <memory>
#include <string>
#include <optional>

namespace zappy::rendering {
    class IRenderer;
}

namespace zappy::core {
    /// Interface pour l'implémentation du pattern Command
    class ICommand {
    public:
        virtual ~ICommand() = default;
        
        /// Exécute la commande
        virtual void execute(rendering::IRenderer& renderer) = 0;
        
        /// Retourne le type de commande
        virtual std::string get_type() const = 0;
        
        /// Valide la commande avant exécution
        virtual bool is_valid() const = 0;
    };
    
    using CommandPtr = std::unique_ptr<ICommand>;
    
    /// Factory pour créer des commandes
    class ICommandFactory {
    public:
        virtual ~ICommandFactory() = default;
        
        /// Crée une commande à partir d'un message
        virtual std::optional<CommandPtr> create_command(const std::string& message) = 0;
        
        /// Enregistre un type de commande
        virtual void register_command_type(const std::string& type) = 0;
    };
    
    using CommandFactoryPtr = std::unique_ptr<ICommandFactory>;
} 