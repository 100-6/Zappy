#include "rendering/AssetManager.hpp"
#include <iostream>
#include <filesystem>
#include <algorithm>

namespace zappy::rendering {
    AssetManager::AssetManager() = default;
    
    AssetManager::~AssetManager() {
        clear_all();
    }
    
    bool AssetManager::load_model(const std::string& name, const std::string& file_path) {
        if (is_model_loaded(name)) {
            std::cout << "AssetManager | Model '" << name << "' already loaded" << std::endl;
            return true;
        }
        
        if (!file_exists(file_path)) {
            std::cerr << "AssetManager | Model file not found: " << file_path << std::endl;
            return false;
        }
        
        auto model_opt = load_model_by_extension(file_path);
        if (!model_opt.has_value()) {
            std::cerr << "AssetManager | Failed to load model: " << file_path << std::endl;
            return false;
        }
        
        loaded_models_[name] = model_opt.value();
        std::cout << "AssetManager | Model '" << name << "' loaded successfully from " << file_path << std::endl;
        return true;
    }
    
    bool AssetManager::load_texture(const std::string& name, const std::string& file_path) {
        if (is_texture_loaded(name)) {
            std::cout << "AssetManager | Texture '" << name << "' already loaded" << std::endl;
            return true;
        }
        
        if (!file_exists(file_path)) {
            std::cerr << "AssetManager | Texture file not found: " << file_path << std::endl;
            return false;
        }
        
        Texture2D texture = LoadTexture(file_path.c_str());
        if (texture.id == 0) {
            std::cerr << "AssetManager | Failed to load texture: " << file_path << std::endl;
            return false;
        }
        
        loaded_textures_[name] = texture;
        std::cout << "AssetManager | Texture '" << name << "' loaded successfully from " << file_path << std::endl;
        return true;
    }
    
    std::optional<Model> AssetManager::get_model(const std::string& name) const {
        auto it = loaded_models_.find(name);
        if (it != loaded_models_.end()) {
            return it->second;
        }
        return std::nullopt;
    }
    
    std::optional<Texture2D> AssetManager::get_texture(const std::string& name) const {
        auto it = loaded_textures_.find(name);
        if (it != loaded_textures_.end()) {
            return it->second;
        }
        return std::nullopt;
    }
    
    void AssetManager::unload_model(const std::string& name) {
        auto it = loaded_models_.find(name);
        if (it != loaded_models_.end()) {
            UnloadModel(it->second);
            loaded_models_.erase(it);
            std::cout << "AssetManager | Model '" << name << "' unloaded" << std::endl;
        }
    }
    
    void AssetManager::unload_texture(const std::string& name) {
        auto it = loaded_textures_.find(name);
        if (it != loaded_textures_.end()) {
            UnloadTexture(it->second);
            loaded_textures_.erase(it);
            std::cout << "AssetManager | Texture '" << name << "' unloaded" << std::endl;
        }
    }
    
    void AssetManager::clear_all() {
        // Décharger tous les modèles
        for (auto& [name, model] : loaded_models_) {
            UnloadModel(model);
        }
        loaded_models_.clear();
        
        // Décharger toutes les textures
        for (auto& [name, texture] : loaded_textures_) {
            UnloadTexture(texture);
        }
        loaded_textures_.clear();
        
        std::cout << "AssetManager | All assets cleared" << std::endl;
    }
    
    bool AssetManager::is_model_loaded(const std::string& name) const {
        return loaded_models_.find(name) != loaded_models_.end();
    }
    
    bool AssetManager::is_texture_loaded(const std::string& name) const {
        return loaded_textures_.find(name) != loaded_textures_.end();
    }
    
    bool AssetManager::file_exists(const std::string& path) const {
        return std::filesystem::exists(path);
    }
    
    std::string AssetManager::get_file_extension(const std::string& path) const {
        size_t dot_pos = path.find_last_of('.');
        if (dot_pos == std::string::npos) {
            return "";
        }
        
        std::string extension = path.substr(dot_pos + 1);
        std::transform(extension.begin(), extension.end(), extension.begin(), ::tolower);
        return extension;
    }
    
    std::optional<Model> AssetManager::load_model_by_extension(const std::string& path) const {
        std::string extension = get_file_extension(path);
        
        Model model;
        
        if (extension == "glb" || extension == "gltf") {
            // Charger les modèles glTF/GLB
            model = LoadModel(path.c_str());
        } else if (extension == "obj") {
            // Charger les modèles OBJ
            model = LoadModel(path.c_str());
        } else if (extension == "iqm") {
            // Charger les modèles IQM (format Raylib)
            model = LoadModel(path.c_str());
        } else {
            std::cerr << "AssetManager | Unsupported model format: " << extension << std::endl;
            return std::nullopt;
        }
        
        // Vérifier si le modèle a été chargé correctement
        if (model.meshCount == 0) {
            UnloadModel(model);
            return std::nullopt;
        }
        
        return model;
    }
} 