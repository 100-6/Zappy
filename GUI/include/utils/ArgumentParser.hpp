#pragma once

#include "utils/IArgumentParser.hpp"
#include <string>
#include <unordered_map>
#include <optional>

namespace zappy::utils {
    /// Implémentation concrète du parser d'arguments
    class ArgumentParser final : public IArgumentParser {
    public:
        ArgumentParser() = default;
        
        // IArgumentParser interface
        bool parse(int argc, char* argv[]) override;
        bool validate() const override;
        std::optional<ApplicationConfig> get_config() const override;
        std::string get_help() const override;
        bool is_help_requested() const override;
        
    private:
        using ArgumentMap = std::unordered_map<std::string, std::string>;
        
        /// Valide le nombre d'arguments
        bool validate_argument_count(int argc) const;
        
        /// Valide le format d'un argument
        bool validate_argument_format(const std::string& arg) const;
        
        /// Vérifie si une option est valide
        bool is_valid_option(const std::string& option) const;
        
        /// Traite un argument individuel
        bool process_argument(int& index, int argc, char* argv[]);
        
        /// Valide le port
        bool validate_port(const std::string& port_str) const;
        
        /// Valide l'hôte
        bool validate_host(const std::string& host) const;
        
        /// Parse un port depuis une chaîne
        std::optional<int> parse_port(const std::string& port_str) const;
        
        // État du parsing
        ArgumentMap arguments_;
        bool parsed_{false};
        bool help_requested_{false};
        
        // Constantes
        static constexpr int MIN_PORT = 1;
        static constexpr int MAX_PORT = 65535;
        static constexpr int EXPECTED_ARGC_WITH_HELP = 2;
        static constexpr int EXPECTED_ARGC_FULL = 5;
        
        static constexpr const char* OPTION_PORT = "-p";
        static constexpr const char* OPTION_HOST = "-h";
        static constexpr const char* OPTION_HELP = "-help";
        
        static constexpr const char* HELP_TEXT = 
            "USAGE: ./zappy_gui -p port -h machine\n"
            "  -p port     Port du serveur (1-65535)\n"
            "  -h machine  Adresse IP ou nom d'hôte du serveur\n"
            "  -help       Affiche cette aide\n";
    };
} 