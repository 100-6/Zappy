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
        
    private:
        void init_camera();
        void update_controls();
        
        Camera camera_;
        float camera_yaw_;
        float camera_pitch_;
    };
} 