#pragma once

#include "rendering/IRenderer.hpp"
#include <raylib.h>
#include <raymath.h>
#include <optional>

namespace zappy::rendering {
    /// Implémentation Raylib du système de rendu
    class RaylibRenderer final : public IRenderer {
    public:
        RaylibRenderer() = default;
        ~RaylibRenderer() override;
        
        // IRenderer interface
        bool initialize(const RendererConfig& config) override;
        void shutdown() override;
        bool should_close() const override;
        void begin_frame() override;
        void end_frame() override;
        void draw_scene() override;
        void set_grid_config(const GridConfig& config) override;
        std::optional<GridConfig> get_grid_config() const override;
        void update_camera() override;
        void center_camera_on_grid() override;
        
    private:
        /// Initialise la caméra
        void initialize_camera();
        
        /// Met à jour les contrôles de la caméra
        void update_camera_controls();
        
        /// Dessine la grille
        void draw_grid() const;
        
        /// Dessine l'interface utilisateur
        void draw_ui() const;
        
        /// Calcule la position centrée de la caméra
        Vector3 calculate_centered_camera_position() const;
        
        /// Calcule la cible centrée de la caméra
        Vector3 calculate_centered_camera_target() const;
        
        // Configuration
        RendererConfig config_;
        std::optional<GridConfig> grid_config_;
        
        // État de la caméra
        Camera camera_{};
        float camera_yaw_{0.0f};
        float camera_pitch_{-PI/8.0f}; // Légèrement vers le bas par défaut
        
        // État d'initialisation
        bool initialized_{false};
        bool camera_centered_{false};
        
        // Constantes
        static constexpr float CAMERA_SPEED = 0.2f;
        static constexpr float MOUSE_SENSITIVITY = 0.003f;
        static constexpr float MIN_PITCH = -PI/2.0f + 0.01f;
        static constexpr float MAX_PITCH = PI/2.0f - 0.01f;
        static constexpr float DEFAULT_DISTANCE_MULTIPLIER = 1.5f;
        static constexpr float MIN_CAMERA_DISTANCE = 15.0f;
    };
} 