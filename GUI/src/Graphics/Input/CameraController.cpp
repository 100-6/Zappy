#include "Graphics/Input/CameraController.hpp"
#include "Core/Types.hpp"
#include <raymath.h>

namespace zappy::graphics {
    CameraController::CameraController() : camera_yaw_(0.0f), camera_pitch_(0.0f), camera_locked_(false), mode_2d_enabled_(false) {
        init_camera();
    }
    
    void CameraController::update() {
        update_controls();
    }
    
    void CameraController::update_for_grid(int grid_width, int grid_height) {
        if (grid_width == 0 || grid_height == 0) return;
        
        
        float center_x = (grid_width * core::CELL_SIZE) / 2.0f - (core::CELL_SIZE / 2.0f);
        float center_z = (grid_height * core::CELL_SIZE) / 2.0f - (core::CELL_SIZE / 2.0f);
        
        
        camera_.target = {center_x, 0.0f, center_z};
        
        
        float grid_factor = fmax(grid_width, grid_height) * 0.8f;
        if (grid_factor < 8.0f) grid_factor = 8.0f;
        if (grid_factor > 20.0f) grid_factor = 20.0f;
        
        
        camera_.position = {
            center_x + grid_factor * 1.2f,  
            grid_factor * 0.8f,             
            center_z                        
        };
        
        
        camera_pitch_ = -PI/4.0f;  
        
        Vector3 horizontal_direction = {camera_.target.x - camera_.position.x, 0.0f, camera_.target.z - camera_.position.z};
        horizontal_direction = Vector3Normalize(horizontal_direction);
        camera_yaw_ = atan2f(horizontal_direction.x, horizontal_direction.z);
    }
    
    const Camera& CameraController::get_camera() const {
        return camera_;
    }
    
    void CameraController::set_camera_locked(bool locked) {
        camera_locked_ = locked;
    }
    
    bool CameraController::is_camera_locked() const {
        return camera_locked_;
    }
    
    void CameraController::set_2d_mode(bool enabled) {
        mode_2d_enabled_ = enabled;
    }
    
    bool CameraController::is_2d_mode() const {
        return mode_2d_enabled_;
    }
    
    void CameraController::switch_to_2d_view(int grid_width, int grid_height) {
        if (!mode_2d_enabled_) {
            save_3d_state();
            mode_2d_enabled_ = true;
        }
        
        
        float center_x = (grid_width * core::CELL_SIZE) / 2.0f - (core::CELL_SIZE / 2.0f);
        float center_z = (grid_height * core::CELL_SIZE) / 2.0f - (core::CELL_SIZE / 2.0f);
        
        
        float max_dimension = fmax(grid_width, grid_height) * core::CELL_SIZE;
        float optimal_height = max_dimension * 0.8f;
        if (optimal_height < 15.0f) optimal_height = 15.0f;
        if (optimal_height > 50.0f) optimal_height = 50.0f;
        
        
        camera_.position = {center_x, optimal_height, center_z};
        camera_.target = {center_x, 0.0f, center_z};
        camera_.up = {0.0f, 0.0f, -1.0f}; 
        
        
        camera_yaw_ = 0.0f;
        camera_pitch_ = -PI/2.0f + 0.1f; 
    }
    
    void CameraController::switch_to_3d_view() {
        if (mode_2d_enabled_) {
            restore_3d_state();
            mode_2d_enabled_ = false;
        }
    }
    
    void CameraController::save_3d_state() {
        saved_3d_position_ = camera_.position;
        saved_3d_target_ = camera_.target;
        saved_3d_yaw_ = camera_yaw_;
        saved_3d_pitch_ = camera_pitch_;
    }
    
    void CameraController::restore_3d_state() {
        camera_.position = saved_3d_position_;
        camera_.target = saved_3d_target_;
        camera_.up = {0.0f, 1.0f, 0.0f}; 
        camera_yaw_ = saved_3d_yaw_;
        camera_pitch_ = saved_3d_pitch_;
    }
    
    void CameraController::init_camera() {
        camera_ = {};
        camera_.up = {0.0f, 1.0f, 0.0f};
        camera_.fovy = 45.0f;
        camera_.projection = CAMERA_PERSPECTIVE;
        
        
        camera_.position = {8.0f, 6.0f, 8.0f};
        camera_.target = {5.0f, 0.0f, 5.0f};
        
        
        Vector3 direction = Vector3Normalize(Vector3Subtract(camera_.target, camera_.position));
        camera_pitch_ = asinf(-direction.y);
        camera_yaw_ = atan2f(direction.x, direction.z);
    }
    
    void CameraController::update_controls() {
        if (camera_locked_ || mode_2d_enabled_) {
            return;
        }
        
        Vector2 mouse_delta = GetMouseDelta();
        
        
        const float mouse_sensitivity = 0.003f;
        camera_yaw_ -= mouse_delta.x * mouse_sensitivity;
        camera_pitch_ -= mouse_delta.y * mouse_sensitivity;
        
        
        camera_pitch_ = Clamp(camera_pitch_, -PI/2.0f + 0.1f, PI/2.0f - 0.1f);
        
        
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
        
        
        const float move_speed = 0.3f;
        
        
        if (IsKeyDown(KEY_W)) camera_.position = Vector3Add(camera_.position, Vector3Scale(forward, move_speed));
        if (IsKeyDown(KEY_S)) camera_.position = Vector3Subtract(camera_.position, Vector3Scale(forward, move_speed));
        if (IsKeyDown(KEY_A)) camera_.position = Vector3Subtract(camera_.position, Vector3Scale(right, move_speed));
        if (IsKeyDown(KEY_D)) camera_.position = Vector3Add(camera_.position, Vector3Scale(right, move_speed));
        if (IsKeyDown(KEY_SPACE)) camera_.position.y += move_speed;
        if (IsKeyDown(KEY_LEFT_CONTROL)) camera_.position.y -= move_speed;
        
        
        camera_.target = Vector3Add(camera_.position, forward);
    }
} 