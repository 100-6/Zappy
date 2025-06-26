#pragma once
#include <raylib.h>

namespace zappy::graphics {
    class CameraController {
    public:
        CameraController();
        ~CameraController() = default;
        
        void update();
        void update_for_grid(int grid_width, int grid_height);
        
        const Camera& get_camera() const;
        
        void set_camera_locked(bool locked);
        bool is_camera_locked() const;
        
        void set_2d_mode(bool enabled);
        bool is_2d_mode() const;
        void switch_to_2d_view(int grid_width, int grid_height);
        void switch_to_3d_view();
        
    private:
        void init_camera();
        void update_controls();
        void save_3d_state();
        void restore_3d_state();
        
        Camera camera_;
        float camera_yaw_;
        float camera_pitch_;
        bool camera_locked_;
        bool mode_2d_enabled_;
        
        
        Vector3 saved_3d_position_;
        Vector3 saved_3d_target_;
        float saved_3d_yaw_;
        float saved_3d_pitch_;
    };
} 