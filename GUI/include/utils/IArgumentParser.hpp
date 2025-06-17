#pragma once

#include <string>
#include <memory>
#include <optional>
#include <map>
#include <vector>

namespace zappy::utils {
    struct ApplicationConfig {
        std::string host;
        int port{0};
        bool show_help{false};
    };
    
    /// Interface pour le parsing des arguments de ligne de commande
    class IArgumentParser {
    public:
        virtual ~IArgumentParser() = default;
        
        /// Parse les arguments de ligne de commande
        virtual bool parse(int argc, char* argv[]) = 0;
        
        /// Valide les arguments parsés
        virtual bool validate() const = 0;
        
        /// Retourne la configuration de l'application
        virtual std::optional<ApplicationConfig> get_config() const = 0;
        
        /// Retourne l'aide
        virtual std::string get_help() const = 0;
        
        /// Vérifie si l'aide a été demandée
        virtual bool is_help_requested() const = 0;
    };
    
    using ArgumentParserPtr = std::unique_ptr<IArgumentParser>;
    
    /// Factory pour créer des parsers d'arguments
    class IArgumentParserFactory {
    public:
        virtual ~IArgumentParserFactory() = default;
        
        /// Crée un parser d'arguments
        virtual ArgumentParserPtr create_parser() = 0;
    };
    
    using ArgumentParserFactoryPtr = std::unique_ptr<IArgumentParserFactory>;
} 