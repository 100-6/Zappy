#pragma once

#include <memory>
#include <optional>

namespace zappy::rendering {
    struct RendererConfig {
        int screen_width{800};
        int screen_height{600};
        const char* title{"Zappy GUI"};
        float target_fps{60.0f};
    };
    
    struct GridConfig {
        int width{0};
        int height{0};
        float cell_size{1.0f};
    };
    
    /// Interface pour le système de rendu
    class IRenderer {
    public:
        virtual ~IRenderer() = default;
        
        /// Initialise le système de rendu
        virtual bool initialize(const RendererConfig& config) = 0;
        
        /// Nettoie le système de rendu
        virtual void shutdown() = 0;
        
        /// Vérifie si la fenêtre doit se fermer
        virtual bool should_close() const = 0;
        
        /// Commence une frame de rendu
        virtual void begin_frame() = 0;
        
        /// Termine une frame de rendu
        virtual void end_frame() = 0;
        
        /// Dessine la scène complète
        virtual void draw_scene() = 0;
        
        /// Configure la grille de jeu
        virtual void set_grid_config(const GridConfig& config) = 0;
        
        /// Retourne la configuration actuelle de la grille
        virtual std::optional<GridConfig> get_grid_config() const = 0;
        
        /// Met à jour les contrôles de la caméra
        virtual void update_camera() = 0;
        
        /// Recentre la caméra sur la grille
        virtual void center_camera_on_grid() = 0;
    };
    
    using RendererPtr = std::unique_ptr<IRenderer>;
    
    /// Factory pour créer des renderers
    class IRendererFactory {
    public:
        virtual ~IRendererFactory() = default;
        
        /// Crée un renderer
        virtual RendererPtr create_renderer() = 0;
    };
    
    using RendererFactoryPtr = std::unique_ptr<IRendererFactory>;
} 