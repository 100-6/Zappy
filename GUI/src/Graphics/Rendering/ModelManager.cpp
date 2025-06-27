#include "Graphics/Rendering/ModelManager.hpp"
#include <iostream>

namespace zappy::graphics {
    ModelManager::ModelManager() 
        : model_loaded_(false), egg_model_loaded_(false), player_model_loaded_(false),
          grass_model_loaded_(false), tree_model_loaded_(false), magic_ring_model_loaded_(false),
          background_loaded_(false), initialized_(false) {
        background_texture_.id = 0;
    }
    
    ModelManager::~ModelManager() {
        std::cout << "DEBUG: Destruction du ModelManager..." << std::endl;
        if (background_loaded_ && background_texture_.id > 0) {
            std::cout << "DEBUG: Libération de la texture de fond..." << std::endl;
            UnloadTexture(background_texture_);
            background_texture_.id = 0;
            std::cout << "DEBUG: Texture libérée" << std::endl;
        }
        if (model_loaded_) {
            std::cout << "DEBUG: Libération du modèle 3D..." << std::endl;
            UnloadModel(resource_model_);
            std::cout << "DEBUG: Modèle libéré" << std::endl;
        }
        if (egg_model_loaded_) {
            std::cout << "DEBUG: Libération du modèle d'œuf..." << std::endl;
            UnloadModel(egg_model_);
            std::cout << "DEBUG: Modèle d'œuf libéré" << std::endl;
        }
        if (player_model_loaded_) {
            std::cout << "DEBUG: Libération du modèle de joueur..." << std::endl;
            UnloadModel(player_model_);
            std::cout << "DEBUG: Modèle de joueur libéré" << std::endl;
        }
        if (grass_model_loaded_) {
            std::cout << "DEBUG: Libération du modèle d'herbe..." << std::endl;
            UnloadModel(grass_model_);
            std::cout << "DEBUG: Modèle d'herbe libéré" << std::endl;
        }
        if (tree_model_loaded_) {
            std::cout << "DEBUG: Libération du modèle d'arbre..." << std::endl;
            UnloadModel(tree_model_);
            std::cout << "DEBUG: Modèle d'arbre libéré" << std::endl;
        }
        if (magic_ring_model_loaded_) {
            std::cout << "DEBUG: Libération du modèle d'anneau magique..." << std::endl;
            UnloadModel(magic_ring_model_);
            std::cout << "DEBUG: Modèle d'anneau magique libéré" << std::endl;
        }
        std::cout << "DEBUG: ModelManager détruit" << std::endl;
    }
    
    bool ModelManager::initialize() {
        if (initialized_) return true;
        
        load_background_texture();
        load_resource_model();
        load_egg_model();
        load_player_model();
        load_grass_model();
        load_tree_model();
        load_magic_ring_model();
        initialized_ = true;
        return true;
    }
    
    void ModelManager::load_background_texture() {
        if (FileExists("assets/test.png")) {
            background_texture_ = LoadTexture("assets/test.png");
            background_loaded_ = true;
        } else {
            int width = 1920, height = 1080; 
            Image background_img = GenImageGradientLinear(width, height, 0, (Color){135, 206, 235, 255}, (Color){25, 25, 112, 255});
            background_texture_ = LoadTextureFromImage(background_img);
            UnloadImage(background_img);
            background_loaded_ = true;
        }
    }
    
    void ModelManager::load_resource_model() {
        if (FileExists("assets/crystal/scene.gltf")) {
            resource_model_ = LoadModel("assets/crystal/scene.gltf");
            model_loaded_ = true;
            std::cout << "Loaded assets/crystal/scene.gltf model" << std::endl;
        } else if (FileExists("./assets/crystal/scene.gltf")) {
            resource_model_ = LoadModel("./assets/crystal/scene.gltf");
            model_loaded_ = true;
            std::cout << "Loaded ./assets/crystal/scene.gltf model from working directory" << std::endl;
        } else {
            std::cout << "Warning: assets/crystal/scene.gltf not found, using fallback geometry" << std::endl;
            model_loaded_ = false;
        }
    }
    
    void ModelManager::load_egg_model() {
        if (FileExists("assets/egg/scene.gltf")) {
            egg_model_ = LoadModel("assets/egg/scene.gltf");
            egg_model_loaded_ = true;
            std::cout << "Loaded egg model from assets/egg/scene.gltf" << std::endl;
        } else if (FileExists("./assets/egg/scene.gltf")) {
            egg_model_ = LoadModel("./assets/egg/scene.gltf");
            egg_model_loaded_ = true;
            std::cout << "Loaded egg model from ./assets/egg/scene.gltf" << std::endl;
        } else {
            std::cout << "Warning: egg model not found, falling back to sphere geometry" << std::endl;
            egg_model_loaded_ = false;
        }
    }
    
    void ModelManager::load_player_model() {
        if (FileExists("assets/player/scene.gltf")) {
            player_model_ = LoadModel("assets/player/scene.gltf");
            if (player_model_.meshCount > 0 && player_model_.meshes != nullptr) {
                player_model_loaded_ = true;
                std::cout << "Loaded player model from assets/player/scene.gltf" << std::endl;
            } else {
                std::cout << "Warning: player model loaded but invalid, falling back to cube geometry" << std::endl;
                player_model_loaded_ = false;
            }
        } else if (FileExists("./assets/player/scene.gltf")) {
            player_model_ = LoadModel("./assets/player/scene.gltf");
            if (player_model_.meshCount > 0 && player_model_.meshes != nullptr) {
                player_model_loaded_ = true;
                std::cout << "Loaded player model from ./assets/player/scene.gltf" << std::endl;
            } else {
                std::cout << "Warning: player model loaded but invalid, falling back to cube geometry" << std::endl;
                player_model_loaded_ = false;
            }
        } else {
            std::cout << "Warning: player model not found, falling back to cube geometry" << std::endl;
            player_model_loaded_ = false;
        }
    }
    
    void ModelManager::load_grass_model() {
        if (FileExists("assets/grass(1)/scene.gltf")) {
            grass_model_ = LoadModel("assets/grass(1)/scene.gltf");
            if (grass_model_.meshCount > 0 && grass_model_.meshes != nullptr) {
                grass_model_loaded_ = true;
                std::cout << "Loaded grass model from assets/grass(1)/scene.gltf" << std::endl;
            } else {
                std::cout << "Warning: grass model loaded but invalid, falling back to cube geometry" << std::endl;
                grass_model_loaded_ = false;
            }
        } else if (FileExists("./assets/grass(1)/scene.gltf")) {
            grass_model_ = LoadModel("./assets/grass(1)/scene.gltf");
            if (grass_model_.meshCount > 0 && grass_model_.meshes != nullptr) {
                grass_model_loaded_ = true;
                std::cout << "Loaded grass model from ./assets/grass(1)/scene.gltf" << std::endl;
            } else {
                std::cout << "Warning: grass model loaded but invalid, falling back to cube geometry" << std::endl;
                grass_model_loaded_ = false;
            }
        } else {
            std::cout << "Warning: grass model not found, falling back to cube geometry" << std::endl;
            grass_model_loaded_ = false;
        }
    }
    
    void ModelManager::load_tree_model() {
        if (FileExists("assets/low_poly_tree/scene.gltf")) {
            tree_model_ = LoadModel("assets/low_poly_tree/scene.gltf");
            if (tree_model_.meshCount > 0 && tree_model_.meshes != nullptr) {
                tree_model_loaded_ = true;
                std::cout << "Loaded tree model from assets/low_poly_tree/scene.gltf" << std::endl;
            } else {
                std::cout << "Warning: tree model loaded but invalid, falling back to cube geometry" << std::endl;
                tree_model_loaded_ = false;
            }
        } else if (FileExists("./assets/low_poly_tree/scene.gltf")) {
            tree_model_ = LoadModel("./assets/low_poly_tree/scene.gltf");
            if (tree_model_.meshCount > 0 && tree_model_.meshes != nullptr) {
                tree_model_loaded_ = true;
                std::cout << "Loaded tree model from ./assets/low_poly_tree/scene.gltf" << std::endl;
            } else {
                std::cout << "Warning: tree model loaded but invalid, falling back to cube geometry" << std::endl;
                tree_model_loaded_ = false;
            }
        } else {
            std::cout << "Warning: tree model not found, falling back to cube geometry" << std::endl;
            tree_model_loaded_ = false;
        }
    }
    
    void ModelManager::load_magic_ring_model() {
        if (FileExists("assets/magic_ring_yellow/scene.gltf")) {
            magic_ring_model_ = LoadModel("assets/magic_ring_yellow/scene.gltf");
            if (magic_ring_model_.meshCount > 0 && magic_ring_model_.meshes != nullptr) {
                magic_ring_model_loaded_ = true;
                if (FileExists("assets/magic_ring_yellow/textures/Material.001_diffuse.png")) {
                    Texture2D ring_texture = LoadTexture("assets/magic_ring_yellow/textures/Material.001_diffuse.png");
                    if (ring_texture.id > 0) {
                        for (int i = 0; i < magic_ring_model_.materialCount; i++) {
                            magic_ring_model_.materials[i].maps[MATERIAL_MAP_DIFFUSE].texture = ring_texture;
                        }
                    }
                }
            } else {
                magic_ring_model_loaded_ = false;
            }
        } else if (FileExists("./assets/magic_ring_yellow/scene.gltf")) {
            magic_ring_model_ = LoadModel("./assets/magic_ring_yellow/scene.gltf");
            if (magic_ring_model_.meshCount > 0 && magic_ring_model_.meshes != nullptr) {
                magic_ring_model_loaded_ = true;
                if (FileExists("./assets/magic_ring_yellow/textures/Material.001_diffuse.png")) {
                    Texture2D ring_texture = LoadTexture("./assets/magic_ring_yellow/textures/Material.001_diffuse.png");
                    if (ring_texture.id > 0) {
                        for (int i = 0; i < magic_ring_model_.materialCount; i++) {
                            magic_ring_model_.materials[i].maps[MATERIAL_MAP_DIFFUSE].texture = ring_texture;
                        }
                    }
                }
            } else {
                magic_ring_model_loaded_ = false;
            }
        } else {
            magic_ring_model_loaded_ = false;
        }
    }
}
