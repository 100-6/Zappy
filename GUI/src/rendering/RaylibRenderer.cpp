#include "rendering/RaylibRenderer.hpp"
#include <iostream>
#include <algorithm>

namespace zappy::rendering {
    RaylibRenderer::~RaylibRenderer() {
        if (initialized_) {
            shutdown();
        }
    }
    
    bool RaylibRenderer::initialize(const RendererConfig& config) {
        if (initialized_) {
            return false;
        }
        
        config_ = config;
        
        InitWindow(config_.screen_width, config_.screen_height, config_.title);
        if (!IsWindowReady()) {
            return false;
        }
        
        SetTargetFPS(static_cast<int>(config_.target_fps));
        DisableCursor();
        
        initialize_camera();
        
        initialized_ = true;
        std::cout << "Renderer | Initialized successfully." << std::endl;
        return true;
    }
    
    void RaylibRenderer::shutdown() {
        if (!initialized_) {
            return;
        }
        
        EnableCursor();
        CloseWindow();
        initialized_ = false;
        std::cout << "Renderer | Shutdown completed." << std::endl;
    }
    
    bool RaylibRenderer::should_close() const {
        return !initialized_ || WindowShouldClose();
    }
    
    void RaylibRenderer::begin_frame() {
        if (!initialized_) {
            return;
        }
        
        update_camera_controls();
        BeginDrawing();
        ClearBackground(RAYWHITE);
    }
    
    void RaylibRenderer::end_frame() {
        if (!initialized_) {
            return;
        }
        
        EndDrawing();
    }
    
    void RaylibRenderer::draw_scene() {
        if (!initialized_) {
            return;
        }
        
        BeginMode3D(camera_);
        {
            draw_grid();
        }
        EndMode3D();
        
        draw_ui();
    }
    
    void RaylibRenderer::set_grid_config(const GridConfig& config) {
        grid_config_ = config;
        
        if (!camera_centered_ && grid_config_->width > 0 && grid_config_->height > 0) {
            center_camera_on_grid();
            camera_centered_ = true;
        }
        
        std::cout << "Renderer | Grid configured: " << config.width << "x" << config.height << std::endl;
    }
    
    std::optional<GridConfig> RaylibRenderer::get_grid_config() const {
        return grid_config_;
    }
    
    void RaylibRenderer::update_camera() {
        update_camera_controls();
    }
    
    void RaylibRenderer::center_camera_on_grid() {
        if (!grid_config_.has_value() || grid_config_->width == 0 || grid_config_->height == 0) {
            return;
        }
        
        camera_.position = calculate_centered_camera_position();
        camera_.target = calculate_centered_camera_target();
        
        // Recalculer les angles de la caméra
        Vector3 direction = Vector3Normalize(Vector3Subtract(camera_.target, camera_.position));
        camera_pitch_ = asinf(-direction.y);
        camera_yaw_ = atan2f(direction.x, direction.z);
        
        std::cout << "Renderer | Camera centered on grid." << std::endl;
    }
    
    void RaylibRenderer::initialize_camera() {
        camera_ = {};
        camera_.up = {0.0f, 1.0f, 0.0f};
        camera_.fovy = 45.0f;
        camera_.projection = CAMERA_PERSPECTIVE;
        camera_.position = {0.0f, 10.0f, 10.0f};
        camera_.target = {0.0f, 0.0f, 0.0f};
    }
    
    void RaylibRenderer::update_camera_controls() {
        Vector2 mouse_delta = GetMouseDelta();
        camera_yaw_ += mouse_delta.x * MOUSE_SENSITIVITY;
        camera_pitch_ -= mouse_delta.y * MOUSE_SENSITIVITY;
        
        // Limiter le pitch pour éviter le retournement
        camera_pitch_ = std::clamp(camera_pitch_, MIN_PITCH, MAX_PITCH);
        
        // Calculer les vecteurs de direction
        Vector3 forward = {
            cosf(camera_pitch_) * sinf(camera_yaw_),
            sinf(camera_pitch_),
            cosf(camera_pitch_) * cosf(camera_yaw_)
        };
        
        Vector3 right = {
            sinf(camera_yaw_ - PI/2.0f),
            0.0f,
            cosf(camera_yaw_ - PI/2.0f)
        };
        
        // Gestion des touches de déplacement
        if (IsKeyDown(KEY_W)) {
            camera_.position = Vector3Add(camera_.position, Vector3Scale(forward, CAMERA_SPEED));
        }
        if (IsKeyDown(KEY_S)) {
            camera_.position = Vector3Subtract(camera_.position, Vector3Scale(forward, CAMERA_SPEED));
        }
        if (IsKeyDown(KEY_A)) {
            camera_.position = Vector3Subtract(camera_.position, Vector3Scale(right, CAMERA_SPEED));
        }
        if (IsKeyDown(KEY_D)) {
            camera_.position = Vector3Add(camera_.position, Vector3Scale(right, CAMERA_SPEED));
        }
        if (IsKeyDown(KEY_SPACE)) {
            camera_.position.y += CAMERA_SPEED;
        }
        if (IsKeyDown(KEY_LEFT_CONTROL)) {
            camera_.position.y -= CAMERA_SPEED;
        }
        
        // Mettre à jour la cible de la caméra
        camera_.target = Vector3Add(camera_.position, forward);
    }
    
    void RaylibRenderer::draw_grid() const {
        if (!grid_config_.has_value() || grid_config_->width == 0 || grid_config_->height == 0) {
            return;
        }
        
        const float cell_size = grid_config_->cell_size;
        
        for (int x = 0; x < grid_config_->width; ++x) {
            for (int z = 0; z < grid_config_->height; ++z) {
                Vector3 position = {
                    x * cell_size,
                    0.0f,
                    z * cell_size
                };
                
                DrawCube(position, cell_size, 0.1f, cell_size, LIGHTGRAY);
                DrawCubeWires(position, cell_size, 0.1f, cell_size, DARKGRAY);
            }
        }
    }
    
    void RaylibRenderer::draw_ui() const {
        DrawText("Zappy 3D GUI", 10, 10, 20, DARKGRAY);
        
        if (grid_config_.has_value() && grid_config_->width > 0) {
            const char* grid_info = TextFormat("Grid: %dx%d", grid_config_->width, grid_config_->height);
            DrawText(grid_info, 10, 40, 16, DARKGRAY);
        }
        
        // Informations de contrôle
        DrawText("WASD: Move | Space/Ctrl: Up/Down | Mouse: Look", 10, config_.screen_height - 25, 14, GRAY);
    }
    
    Vector3 RaylibRenderer::calculate_centered_camera_position() const {
        if (!grid_config_.has_value()) {
            return {0.0f, 10.0f, 10.0f};
        }
        
        float center_x = (grid_config_->width * grid_config_->cell_size) / 2.0f - (grid_config_->cell_size / 2.0f);
        float center_z = (grid_config_->height * grid_config_->cell_size) / 2.0f - (grid_config_->cell_size / 2.0f);
        
        float distance = std::max(grid_config_->width, grid_config_->height) * grid_config_->cell_size * DEFAULT_DISTANCE_MULTIPLIER;
        distance = std::max(distance, MIN_CAMERA_DISTANCE);
        
        return {
            center_x - distance * 0.6f,
            distance * 0.6f,
            center_z - distance * 0.8f
        };
    }
    
    Vector3 RaylibRenderer::calculate_centered_camera_target() const {
        if (!grid_config_.has_value()) {
            return {0.0f, 0.0f, 0.0f};
        }
        
        float center_x = (grid_config_->width * grid_config_->cell_size) / 2.0f - (grid_config_->cell_size / 2.0f);
        float center_z = (grid_config_->height * grid_config_->cell_size) / 2.0f - (grid_config_->cell_size / 2.0f);
        
        return {center_x, 0.0f, center_z};
    }
} 