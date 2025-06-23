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
        
    private:
        void init_camera();
        void update_controls();
        
        Camera camera_;
        float camera_yaw_;
        float camera_pitch_;
        bool camera_locked_;
    };
} 