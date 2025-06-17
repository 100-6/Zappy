#include "utils/ArgumentParser.hpp"
#include <algorithm>
#include <stdexcept>
#include <regex>

namespace zappy::utils {
    bool ArgumentParser::parse(int argc, char* argv[]) {
        if (parsed_) {
            return false;
        }
        
        if (!validate_argument_count(argc)) {
            return false;
        }
        
        // Vérifier si l'aide est demandée
        if (argc == EXPECTED_ARGC_WITH_HELP && std::string(argv[1]) == OPTION_HELP) {
            help_requested_ = true;
            parsed_ = true;
            return true;
        }
        
        // Parser les arguments normaux
        for (int i = 1; i < argc; ++i) {
            if (!process_argument(i, argc, argv)) {
                return false;
            }
        }
        
        parsed_ = true;
        return true;
    }
    
    bool ArgumentParser::validate() const {
        if (!parsed_) {
            return false;
        }
        
        if (help_requested_) {
            return true;
        }
        
        // Vérifier que tous les arguments requis sont présents
        auto port_it = arguments_.find(OPTION_PORT);
        auto host_it = arguments_.find(OPTION_HOST);
        
        if (port_it == arguments_.end() || host_it == arguments_.end()) {
            return false;
        }
        
        // Valider le port et l'hôte
        return validate_port(port_it->second) && validate_host(host_it->second);
    }
    
    std::optional<ApplicationConfig> ArgumentParser::get_config() const {
        if (!validate()) {
            return std::nullopt;
        }
        
        if (help_requested_) {
            ApplicationConfig config{};
            config.show_help = true;
            return config;
        }
        
        auto port_opt = parse_port(arguments_.at(OPTION_PORT));
        if (!port_opt.has_value()) {
            return std::nullopt;
        }
        
        ApplicationConfig config{};
        config.host = arguments_.at(OPTION_HOST);
        config.port = port_opt.value();
        config.show_help = false;
        
        return config;
    }
    
    std::string ArgumentParser::get_help() const {
        return HELP_TEXT;
    }
    
    bool ArgumentParser::is_help_requested() const {
        return help_requested_;
    }
    
    bool ArgumentParser::validate_argument_count(int argc) const {
        return argc == EXPECTED_ARGC_WITH_HELP || argc == EXPECTED_ARGC_FULL;
    }
    
    bool ArgumentParser::validate_argument_format(const std::string& arg) const {
        return !arg.empty() && arg[0] == '-';
    }
    
    bool ArgumentParser::is_valid_option(const std::string& option) const {
        return option == OPTION_PORT || option == OPTION_HOST || option == OPTION_HELP;
    }
    
    bool ArgumentParser::process_argument(int& index, int argc, char* argv[]) {
        std::string option(argv[index]);
        
        if (!validate_argument_format(option)) {
            return false;
        }
        
        if (!is_valid_option(option)) {
            return false;
        }
        
        if (option == OPTION_HELP) {
            help_requested_ = true;
            return true;
        }
        
        // Les autres options nécessitent une valeur
        if (index + 1 >= argc) {
            return false;
        }
        
        std::string value(argv[index + 1]);
        arguments_[option] = value;
        ++index; // Passer la valeur
        
        return true;
    }
    
    bool ArgumentParser::validate_port(const std::string& port_str) const {
        auto port_opt = parse_port(port_str);
        return port_opt.has_value();
    }
    
    bool ArgumentParser::validate_host(const std::string& host) const {
        if (host.empty() || host.length() > 253) {
            return false;
        }
        
        // Validation basique d'IPv4
        std::regex ipv4_regex(R"(^(\d{1,3})\.(\d{1,3})\.(\d{1,3})\.(\d{1,3})$)");
        std::smatch match;
        
        if (std::regex_match(host, match, ipv4_regex)) {
            // Vérifier que chaque octet est dans la plage valide
            for (int i = 1; i <= 4; ++i) {
                int octet = std::stoi(match[i].str());
                if (octet < 0 || octet > 255) {
                    return false;
                }
            }
            return true;
        }
        
        // Validation basique d'un nom d'hôte
        std::regex hostname_regex(R"(^([a-zA-Z0-9]([a-zA-Z0-9\-]{0,61}[a-zA-Z0-9])?\.)*[a-zA-Z0-9]([a-zA-Z0-9\-]{0,61}[a-zA-Z0-9])?$)");
        return std::regex_match(host, hostname_regex);
    }
    
    std::optional<int> ArgumentParser::parse_port(const std::string& port_str) const {
        try {
            // Vérifier que la chaîne ne contient que des chiffres
            if (port_str.empty() || !std::all_of(port_str.begin(), port_str.end(), ::isdigit)) {
                return std::nullopt;
            }
            
            int port = std::stoi(port_str);
            if (port < MIN_PORT || port > MAX_PORT) {
                return std::nullopt;
            }
            
            return port;
        } catch (const std::exception&) {
            return std::nullopt;
        }
    }
} 