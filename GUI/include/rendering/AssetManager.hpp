#pragma once

#include <string>
#include <memory>
#include <unordered_map>
#include <optional>
#include <raylib.h>

namespace zappy::rendering {
    /// Gestionnaire d'assets 3D moderne avec support glTF/GLB
    class AssetManager {
    public:
        AssetManager();
        ~AssetManager();
        
        /// Charge un modèle 3D depuis un fichier
        bool load_model(const std::string& name, const std::string& file_path);
        
        /// Charge une texture depuis un fichier
        bool load_texture(const std::string& name, const std::string& file_path);
        
        /// Récupère un modèle chargé
        std::optional<Model> get_model(const std::string& name) const;
        
        /// Récupère une texture chargée
        std::optional<Texture2D> get_texture(const std::string& name) const;
        
        /// Décharge un modèle de la mémoire
        void unload_model(const std::string& name);
        
        /// Décharge une texture de la mémoire
        void unload_texture(const std::string& name);
        
        /// Décharge tous les assets
        void clear_all();
        
        /// Vérifie si un modèle est chargé
        bool is_model_loaded(const std::string& name) const;
        
        /// Vérifie si une texture est chargée
        bool is_texture_loaded(const std::string& name) const;
        
        /// Constantes pour les chemins d'assets
        static constexpr const char* MODELS_PATH = "assets/models/";
        static constexpr const char* TEXTURES_PATH = "assets/textures/";
        
    private:
        /// Cache des modèles chargés
        std::unordered_map<std::string, Model> loaded_models_;
        
        /// Cache des textures chargées
        std::unordered_map<std::string, Texture2D> loaded_textures_;
        
        /// Vérifie si un fichier existe
        bool file_exists(const std::string& path) const;
        
        /// Obtient l'extension d'un fichier
        std::string get_file_extension(const std::string& path) const;
        
        /// Charge un modèle selon son extension
        std::optional<Model> load_model_by_extension(const std::string& path) const;
    };
    
    using AssetManagerPtr = std::unique_ptr<AssetManager>;
} 