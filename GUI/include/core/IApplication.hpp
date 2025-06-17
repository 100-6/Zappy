#pragma once

#include <memory>

namespace zappy::core {
    /// Interface définissant le comportement d'une application
    class IApplication {
    public:
        virtual ~IApplication() = default;
        
        /// Initialise l'application
        virtual bool initialize() = 0;
        
        /// Lance la boucle principale de l'application
        virtual void run() = 0;
        
        /// Nettoie les ressources de l'application
        virtual void shutdown() = 0;
    };
    
    using ApplicationPtr = std::unique_ptr<IApplication>;
} 