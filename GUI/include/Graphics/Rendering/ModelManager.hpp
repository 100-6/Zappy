#pragma once
#include <raylib.h>

namespace zappy::graphics {
    class ModelManager {
    public:
        ModelManager();
        ~ModelManager();
        
        bool initialize();
        
        // Model getters
        const Model& get_resource_model() const { return resource_model_; }
        const Model& get_egg_model() const { return egg_model_; }
        const Model& get_player_model() const { return player_model_; }
        const Model& get_grass_model() const { return grass_model_; }
        const Model& get_tree_model() const { return tree_model_; }
        const Model& get_magic_ring_model() const { return magic_ring_model_; }
        
        // Model availability checks
        bool is_resource_model_loaded() const { return model_loaded_; }
        bool is_egg_model_loaded() const { return egg_model_loaded_; }
        bool is_player_model_loaded() const { return player_model_loaded_; }
        bool is_grass_model_loaded() const { return grass_model_loaded_; }
        bool is_tree_model_loaded() const { return tree_model_loaded_; }
        bool is_magic_ring_model_loaded() const { return magic_ring_model_loaded_; }
        
        // Background texture
        const Texture2D& get_background_texture() const { return background_texture_; }
        bool is_background_loaded() const { return background_loaded_; }
        
    private:
        void load_background_texture();
        void load_resource_model();
        void load_egg_model();
        void load_player_model();
        void load_grass_model();
        void load_tree_model();
        void load_magic_ring_model();
        
        // Models
        Model resource_model_;
        bool model_loaded_;
        Model egg_model_;
        bool egg_model_loaded_;
        Model player_model_;
        bool player_model_loaded_;
        Model grass_model_;
        bool grass_model_loaded_;
        Model tree_model_;
        bool tree_model_loaded_;
        Model magic_ring_model_;
        bool magic_ring_model_loaded_;
        
        // Background
        Texture2D background_texture_;
        bool background_loaded_;
        
        bool initialized_;
    };
}
