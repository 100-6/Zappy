#include "core/ZappyApplication.hpp"
#include "factories/ConcreteFactories.hpp"
#include "utils/ArgumentParser.hpp"
#include <iostream>
#include <memory>
#include <exception>

namespace {
    constexpr int SUCCESS_EXIT_CODE = 0;
    constexpr int ERROR_EXIT_CODE = 84;
    
    /// Affiche l'aide de l'application
    void show_help(const zappy::utils::IArgumentParser& parser) {
        std::cout << parser.get_help() << std::endl;
    }
    
    /// Crée l'application avec injection de dépendances
    std::unique_ptr<zappy::core::ZappyApplication> create_application() {
        try {
            // Créer les factories
            auto network_factory = std::make_unique<zappy::factories::TcpNetworkClientFactory>();
            auto renderer_factory = std::make_unique<zappy::factories::RaylibRendererFactory>();
            auto command_factory = std::make_unique<zappy::factories::CommandFactoryImpl>();
            
            // Créer les dépendances
            auto network_client = network_factory->create_client();
            auto renderer = renderer_factory->create_renderer();
            
            // Créer l'application
            return std::make_unique<zappy::core::ZappyApplication>(
                std::move(network_client),
                std::move(renderer),
                std::move(command_factory)
            );
        } catch (const std::exception& e) {
            std::cerr << "Erreur lors de la création de l'application: " << e.what() << std::endl;
            return nullptr;
        }
    }
    
    /// Point d'entrée principal avec gestion d'erreurs
    int run_application(int argc, char* argv[]) {
        try {
            // Parser les arguments
            auto parser_factory = std::make_unique<zappy::factories::ArgumentParserFactory>();
            auto parser = parser_factory->create_parser();
            
            if (!parser->parse(argc, argv)) {
                std::cerr << "Erreur: Arguments invalides." << std::endl;
                show_help(*parser);
                return ERROR_EXIT_CODE;
            }
            
            if (!parser->validate()) {
                std::cerr << "Erreur: Validation des arguments échouée." << std::endl;
                show_help(*parser);
                return ERROR_EXIT_CODE;
            }
            
            auto config_opt = parser->get_config();
            if (!config_opt.has_value()) {
                std::cerr << "Erreur: Impossible d'obtenir la configuration." << std::endl;
                return ERROR_EXIT_CODE;
            }
            
            const auto& config = config_opt.value();
            
            // Si l'aide est demandée
            if (config.show_help) {
                show_help(*parser);
                return SUCCESS_EXIT_CODE;
            }
            
            // Créer et configurer l'application
            auto app = create_application();
            if (!app) {
                std::cerr << "Erreur: Impossible de créer l'application." << std::endl;
                return ERROR_EXIT_CODE;
            }
            
            if (!app->configure(config)) {
                std::cerr << "Erreur: Configuration de l'application échouée." << std::endl;
                return ERROR_EXIT_CODE;
            }
            
            // Initialiser et lancer l'application
            if (!app->initialize()) {
                std::cerr << "Erreur: Initialisation de l'application échouée." << std::endl;
                return ERROR_EXIT_CODE;
            }
            
            app->run();
            app->shutdown();
            
            std::cout << "Application terminée avec succès." << std::endl;
            return SUCCESS_EXIT_CODE;
            
        } catch (const std::exception& e) {
            std::cerr << "Erreur critique: " << e.what() << std::endl;
            return ERROR_EXIT_CODE;
        } catch (...) {
            std::cerr << "Erreur critique inconnue." << std::endl;
            return ERROR_EXIT_CODE;
        }
    }
}

int main(int argc, char* argv[]) {
    return run_application(argc, argv);
}