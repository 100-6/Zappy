#include "Core/Application.hpp"
#include "Config/ArgumentParser.hpp"
#include <iostream>
#include <memory>

int main(int argc, char* argv[]) {
    try {
        zappy::config::ArgumentParser parser(argc, argv);
        auto config = parser.parse();
        
        if (config.show_help) {
            parser.print_usage();
            return 0;
        }
        
        auto app = std::make_unique<zappy::core::Application>();
        
        if (!app->initialize(config.host, config.port)) {
            std::cerr << "Failed to initialize application\n";
            return 1;
        }
        
        int result = app->run();
        
        return result;
        
    } catch (const zappy::config::ArgumentException& e) {
        std::cerr << "Argument error: " << e.what() << "\n\n";
        zappy::config::ArgumentParser parser(argc, argv);
        parser.print_usage();
        return 1;
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
}