#pragma once
#include "ModelManager.hpp"
#include <raylib.h>
#include <chrono>
#include <vector>
#include <optional>
#include <utility>

namespace zappy::graphics {
    class EffectRenderer {
    public:
        struct LevelUpEffect {
            int x, y;
            std::chrono::steady_clock::time_point start_time;
            float duration;
        };
        
        EffectRenderer(const ModelManager& model_manager);
        
        void add_level_up_effect(int x, int y);
        void remove_level_up_effect(int x, int y);
        void update_level_up_effects();
        void render_magic_rings();
        void render_tile_highlight(const std::optional<std::pair<int, int>>& selected_tile);
        
    private:
        const ModelManager& model_manager_;
        std::vector<LevelUpEffect> level_up_effects_;
    };
}
