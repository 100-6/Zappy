#include "Graphics/Rendering/SceneRenderer.hpp"
#include "Core/Types.hpp"
#include <iostream>
#include <cmath>
#include <vector>

#ifndef PI
#define PI 3.14159265358979323846f
#endif

namespace zappy::graphics {
    SceneRenderer::SceneRenderer(interfaces::IGameState* game_state) 
        : game_state_(game_state), background_loaded_(false), initialized_(false), 
          model_loaded_(false), egg_model_loaded_(false), player_model_loaded_(false), 
          grass_model_loaded_(false), tree_model_loaded_(false), magic_ring_model_loaded_(false), trees_enabled_(true) {
        background_texture_.id = 0;
    }
    
    SceneRenderer::~SceneRenderer() {
        std::cout << "DEBUG: Destruction du SceneRenderer..." << std::endl;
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
        std::cout << "DEBUG: SceneRenderer détruit" << std::endl;
    }
    
    bool SceneRenderer::initialize() {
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
    
    void SceneRenderer::load_background_texture() {
        
        if (FileExists("test.png")) {
            background_texture_ = LoadTexture("test.png");
            background_loaded_ = true;
        } else {
            int width = 1920, height = 1080; 
            Image background_img = GenImageGradientLinear(width, height, 0, (Color){135, 206, 235, 255}, (Color){25, 25, 112, 255});
            background_texture_ = LoadTextureFromImage(background_img);
            UnloadImage(background_img);
            background_loaded_ = true;
        }
    }
    
    void SceneRenderer::load_resource_model() {
        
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
    
    void SceneRenderer::load_egg_model() {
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
    
    void SceneRenderer::load_player_model() {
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
    
    void SceneRenderer::load_grass_model() {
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
    
    void SceneRenderer::load_tree_model() {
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
    
    void SceneRenderer::load_magic_ring_model() {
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
    
    void SceneRenderer::render_scene(const Camera& camera, int grid_width, int grid_height, bool menu_open) {
        
        if (!initialized_) {
            initialize();
        }
        
        
        handle_mouse_input(camera, grid_width, grid_height, menu_open);
        
        render_background();
        
        
        BeginMode3D(camera);
        {
            render_grid(grid_width, grid_height);
            render_tile_highlight(); 
            if (trees_enabled_) {
                render_trees(grid_width, grid_height);
            }
            render_players();
            render_eggs();
            update_level_up_effects();
            render_magic_rings();
        }
        EndMode3D();
    }
    
    void SceneRenderer::set_game_state(interfaces::IGameState* game_state) {
        game_state_ = game_state;
    }
    
    void SceneRenderer::render_background() {
        if (background_loaded_ && background_texture_.id > 0) {
            int screen_width = GetScreenWidth();
            int screen_height = GetScreenHeight();
            Rectangle source = {0, 0, (float)background_texture_.width, (float)background_texture_.height};
            Rectangle dest = {0, 0, (float)screen_width, (float)screen_height};
            Vector2 origin = {0, 0};
            DrawTexturePro(background_texture_, source, dest, origin, 0.0f, WHITE);
        }
    }
    
    void SceneRenderer::render_grid(int grid_width, int grid_height) {
        if (grid_width == 0 || grid_height == 0) {
            grid_width = 10;
            grid_height = 10;
        }
        
        for (int x = 0; x < grid_width; x++) {
            for (int z = 0; z < grid_height; z++) {
                Vector3 pos = {x * core::CELL_SIZE, 0.0f, z * core::CELL_SIZE};
                Color cell_color = ((x + z) % 2 == 0) ? (Color){34, 139, 34, 255} : (Color){0, 100, 0, 255};
                
                if (grass_model_loaded_) {
                    DrawCube(pos, core::CELL_SIZE, 0.2f, core::CELL_SIZE, cell_color);
                    
                    float grass_scale = 0.005f;
                    Vector3 grass_pos = {
                        x * core::CELL_SIZE, 
                        0.13f, 
                        z * core::CELL_SIZE
                    };
                    Color grass_color = cell_color;
                    DrawModel(grass_model_, grass_pos, grass_scale, grass_color);
                } else {
                    DrawCube(pos, core::CELL_SIZE, 0.2f, core::CELL_SIZE, cell_color);
                }
                
                DrawCubeWires(pos, core::CELL_SIZE, 0.2f, core::CELL_SIZE, BLACK);
                
                if (game_state_) {
                    const auto& tile_content = game_state_->get_tile(x, z);
                    render_resources_on_tile(pos, tile_content);
                }
            }
        }
    }
    
    void SceneRenderer::render_trees(int grid_width, int grid_height) {
        if (grid_width <= 0 || grid_height <= 0) return;
        
        std::vector<std::pair<int, int>> tree_positions;
        
        if (grid_width > 2 && grid_height > 2) {
            tree_positions.push_back({1, 1});
            tree_positions.push_back({grid_width - 2, 1});
            tree_positions.push_back({1, grid_height - 2});
            tree_positions.push_back({grid_width - 2, grid_height - 2});
        }
        
        if (grid_width > 6 && grid_height > 6) {
            tree_positions.push_back({grid_width / 2, 2});
            tree_positions.push_back({grid_width / 2, grid_height - 3});
            tree_positions.push_back({2, grid_height / 2});
            tree_positions.push_back({grid_width - 3, grid_height / 2});
            
            if (grid_width > 10 && grid_height > 10) {
                tree_positions.push_back({grid_width / 3, grid_height / 3});
                tree_positions.push_back({2 * grid_width / 3, grid_height / 3});
                tree_positions.push_back({grid_width / 3, 2 * grid_height / 3});
                tree_positions.push_back({2 * grid_width / 3, 2 * grid_height / 3});
            }
        }
        
        const float tree_scale = 0.13f;
        const float tree_height_offset = 0.1f;
        Color tree_color = {34, 139, 34, 255};
        
        for (const auto& pos : tree_positions) {
            Vector3 tree_position = {
                pos.first * core::CELL_SIZE,
                tree_height_offset,
                pos.second * core::CELL_SIZE
            };
            
            if (tree_model_loaded_ && tree_model_.meshCount > 0 && tree_model_.meshes != nullptr) {
                DrawModel(tree_model_, tree_position, tree_scale, tree_color);
            } else {
                const float trunk_size = 0.1f;
                const float crown_size = 0.3f;
                
                Vector3 trunk_pos = {tree_position.x, tree_position.y + trunk_size / 2, tree_position.z};
                DrawCube(trunk_pos, trunk_size, trunk_size, trunk_size, (Color){139, 69, 19, 255});
                
                Vector3 crown_pos = {tree_position.x, tree_position.y + trunk_size + crown_size / 2, tree_position.z};
                DrawCube(crown_pos, crown_size, crown_size, crown_size, tree_color);
                DrawCubeWires(crown_pos, crown_size, crown_size, crown_size, BLACK);
            }
        }
    }
    
    void SceneRenderer::render_players() {
        if (!game_state_) {
            return;
        }

        const float player_scale = 5.0f;
        const float player_height_offset = 0.1f;
        
        const auto& players = game_state_->get_all_players();
        
        for (const auto& [player_id, player] : players) {
            Vector3 player_position = {
                player.position.x * core::CELL_SIZE,
                player.position.y + player_height_offset,
                player.position.z * core::CELL_SIZE
            };

            Color player_color = WHITE;

            if (player_model_loaded_ && player_model_.meshCount > 0) {
                if (player_model_.meshes != nullptr) {
                    DrawModel(player_model_, player_position, player_scale, player_color);
                } else {
                    const float player_size = 0.4f;
                    Color fallback_color = WHITE;
                    
                    DrawCube(player_position, player_size, player_size * 1.5f, player_size, fallback_color);
                    DrawCubeWires(player_position, player_size, player_size * 1.5f, player_size, BLACK);
                }
            } else {
                const float player_size = 0.4f; 
                Color fallback_color = WHITE;
                
                DrawCube(player_position, player_size, player_size * 1.5f, player_size, fallback_color);
                DrawCubeWires(player_position, player_size, player_size * 1.5f, player_size, BLACK);
            }
        }
    }

    void SceneRenderer::render_eggs() {
        if (!game_state_) return;
        
        const float egg_scale = 0.225f; 
        const float egg_height_offset = 0.1f; 
        Color egg_color = {255, 255, 255, 255};

        const auto& eggs = game_state_->get_eggs();
        for (const auto& egg : eggs) {
            if (egg_model_loaded_) {
                
                Vector3 egg_position = {
                    static_cast<float>(egg.position.x),
                    egg.position.y + egg_height_offset,
                    static_cast<float>(egg.position.z)
                };
                
                DrawModel(egg_model_, egg_position, egg_scale, egg_color);
            } else {
                
                const float egg_radius = 0.15f; 
                Vector3 egg_position = {
                    static_cast<float>(egg.position.x),
                    egg.position.y + egg_height_offset,
                    static_cast<float>(egg.position.z)
                };
                DrawSphere(egg_position, egg_radius, egg_color);
                DrawSphereWires(egg_position, egg_radius, 8, 8, BLACK);
            }
        }
    }
    
    void SceneRenderer::render_resources_on_tile(Vector3 position, const interfaces::TileContent& content) {
        const float resource_size = 0.15f;  
        const float height_offset = 0.08f;  
        
        
        for (int resource_type = 0; resource_type < 7; resource_type++) {
            int quantity = content.resources[resource_type];
            if (quantity > 0) {
                Color resource_color = get_resource_color(resource_type);
                
                
                int max_display = std::min(quantity, 5); 
                for (int i = 0; i < max_display; i++) {
                    Vector3 offset = get_resource_position_offset(resource_type);
                    Vector3 resource_pos = {
                        position.x + offset.x,
                        position.y + height_offset + offset.y,
                        position.z + offset.z
                    };
                    
                    
                    if (model_loaded_) {
                        
                        resource_model_.materials[0].maps[MATERIAL_MAP_DIFFUSE].color = resource_color;
                        DrawModel(resource_model_, resource_pos, resource_size, resource_color);
                    } else {
                        
                        DrawCube(resource_pos, resource_size, resource_size, resource_size, resource_color);
                        DrawCubeWires(resource_pos, resource_size, resource_size, resource_size, BLACK);
                    }
                }
            }
        }
    }
    
    Color SceneRenderer::get_resource_color(int resource_type) {
        switch (resource_type) {
            case 0: return (Color){255, 215, 0, 255};   
            case 1: return (Color){128, 128, 128, 255}; 
            case 2: return (Color){139, 69, 19, 255};   
            case 3: return (Color){0, 255, 255, 255};   
            case 4: return (Color){255, 0, 255, 255};   
            case 5: return (Color){0, 0, 255, 255};     
            case 6: return (Color){255, 0, 0, 255};     
            default: return WHITE;
        }
    }
    
    Vector3 SceneRenderer::get_resource_position_offset(int resource_type) {
        
        float angle = (resource_type * 2.0f * PI) / 7.0f; 
        float radius = 0.25f;  
        
        
        float stack_height = 0.0f;
        
        return {
            radius * cosf(angle),
            stack_height,
            radius * sinf(angle)
        };
    }
    
    void SceneRenderer::add_level_up_effect(int x, int y) {
        LevelUpEffect effect;
        effect.x = x;
        effect.y = y;
        effect.start_time = std::chrono::steady_clock::now();
        effect.duration = 300.0f; 
        level_up_effects_.push_back(effect);
    }
    
    void SceneRenderer::remove_level_up_effect(int x, int y) {
        level_up_effects_.erase(
            std::remove_if(level_up_effects_.begin(), level_up_effects_.end(),
                [x, y](const LevelUpEffect& effect) {
                    return effect.x == x && effect.y == y;
                }),
            level_up_effects_.end()
        );
    }
    
    void SceneRenderer::update_level_up_effects() {
        auto current_time = std::chrono::steady_clock::now();
        
        level_up_effects_.erase(
            std::remove_if(level_up_effects_.begin(), level_up_effects_.end(),
                [current_time](const LevelUpEffect& effect) {
                    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
                        current_time - effect.start_time).count() / 1000.0f;
                    return elapsed >= effect.duration;
                }),
            level_up_effects_.end()
        );
    }
    
    void SceneRenderer::render_magic_rings() {
        if (level_up_effects_.empty()) return;
        
        auto current_time = std::chrono::steady_clock::now();
        const float ring_scale = 0.225f;  
        const float ring_height_offset = 0.35f;  
        
        for (const auto& effect : level_up_effects_) {
            
            auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
                current_time - effect.start_time).count() / 1000.0f;
            
            float animation_progress = elapsed / effect.duration; 
            float rotation_speed = 25.0f; 
            float rotation_angle = elapsed * rotation_speed;
            
            
            float pulse_scale = 1.0f + 0.15f * sinf(elapsed * 1.5f * PI); 
            float final_scale = ring_scale * pulse_scale;
            
            
            float alpha = 1.0f;
            if (animation_progress > 0.7f) {
                alpha = 1.0f - ((animation_progress - 0.7f) / 0.3f);
            }
            
            Vector3 ring_position = {
                effect.x * core::CELL_SIZE,
                ring_height_offset,
                effect.y * core::CELL_SIZE
            };
            
            Color ring_color = {255, 255, 255, (unsigned char)(255 * alpha)}; 
            
            if (magic_ring_model_loaded_ && magic_ring_model_.meshCount > 0) {
                
                DrawModelEx(magic_ring_model_, ring_position, {0, 1, 0}, rotation_angle, 
                           {final_scale, final_scale, final_scale}, ring_color);
            } else {
                
                Color fallback_color = {255, 215, 0, (unsigned char)(255 * alpha)}; 
                DrawCylinderWires(ring_position, 0.12f * final_scale, 0.18f * final_scale, 0.015f, 16, fallback_color);
                
                for (int i = 0; i < 8; i++) {
                    float particle_angle = (i * 2.0f * PI / 8.0f) + rotation_angle * PI / 180.0f;
                    Vector3 particle_pos = {
                        ring_position.x + 0.15f * final_scale * cosf(particle_angle),
                        ring_position.y + 0.04f + 0.015f * sinf(elapsed * 3.0f + i), 
                        ring_position.z + 0.15f * final_scale * sinf(particle_angle)
                    };
                    DrawCube(particle_pos, 0.008f, 0.008f, 0.008f, fallback_color);
                }
            }
        }
    }

    
    void SceneRenderer::handle_mouse_input(const Camera& camera, int grid_width, int grid_height, bool menu_open) {
        
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && !menu_open) {
            Vector2 mouse_pos = GetMousePosition();
            auto [tile_x, tile_y] = screen_to_tile_coordinates(camera, mouse_pos, grid_width, grid_height);
            
            if (is_valid_tile(tile_x, tile_y, grid_width, grid_height)) {
                
                if (selected_tile_.has_value() && selected_tile_.value().first == tile_x && selected_tile_.value().second == tile_y) {
                    clear_selected_tile();
                } else {
                    set_selected_tile(tile_x, tile_y);
                }
            } else {
                
                clear_selected_tile();
            }
        }
    }

    std::optional<std::pair<int, int>> SceneRenderer::get_selected_tile() const {
        return selected_tile_;
    }

    void SceneRenderer::set_selected_tile(int x, int y) {
        selected_tile_ = std::make_pair(x, y);
    }

    void SceneRenderer::clear_selected_tile() {
        selected_tile_.reset();
    }

    void SceneRenderer::render_tile_highlight() {
        if (!selected_tile_.has_value()) return;
        
        auto [x, y] = selected_tile_.value();
        Vector3 pos = {x * core::CELL_SIZE, 0.02f, y * core::CELL_SIZE};
        
        float time = GetTime();
        
        
        float pulse = (sinf(time * 2.5f) + 1.0f) * 0.5f; 
        float alpha = 0.8f + pulse * 0.2f; 
        
        
        Color highlight_color = {255, 255, 0, static_cast<unsigned char>(alpha * 255)}; 
        
        
        DrawCube(pos, core::CELL_SIZE, 0.12f, core::CELL_SIZE, highlight_color);
        
        
        Vector3 second_pos = {pos.x, pos.y + 0.06f, pos.z};
        Color second_color = {255, 215, 0, static_cast<unsigned char>(alpha * 180)}; 
        DrawCube(second_pos, core::CELL_SIZE * 0.9f, 0.04f, core::CELL_SIZE * 0.9f, second_color);
        
        
        Color border_bright = {255, 255, 255, 255}; 
        Color border_medium = {255, 215, 0, 255};   
        Color border_dark = {255, 140, 0, 255};     
        
        
        DrawCubeWires(pos, core::CELL_SIZE, 0.12f, core::CELL_SIZE, border_bright);
        
        
        Vector3 mid_pos = {pos.x, pos.y + 0.02f, pos.z};
        DrawCubeWires(mid_pos, core::CELL_SIZE + 0.02f, 0.08f, core::CELL_SIZE + 0.02f, border_medium);
        
        
        Vector3 outer_pos = {pos.x, pos.y + 0.04f, pos.z};
        DrawCubeWires(outer_pos, core::CELL_SIZE + 0.08f, 0.04f, core::CELL_SIZE + 0.08f, border_dark);
        
        
        float corner_height = 1.2f; 
        float height_pulse = 0.2f + 0.3f * sinf(time * 3.0f); 
        
        Vector3 corners[4] = {
            {pos.x - core::CELL_SIZE/2, pos.y, pos.z - core::CELL_SIZE/2},
            {pos.x + core::CELL_SIZE/2, pos.y, pos.z - core::CELL_SIZE/2},
            {pos.x - core::CELL_SIZE/2, pos.y, pos.z + core::CELL_SIZE/2},
            {pos.x + core::CELL_SIZE/2, pos.y, pos.z + core::CELL_SIZE/2}
        };
        
        for (int i = 0; i < 4; i++) {
            Vector3 start = corners[i];
            Vector3 end = {start.x, start.y + corner_height + height_pulse, start.z};
            
            
            DrawLine3D(start, end, border_bright);
            
            Vector3 start2 = {start.x + 0.03f, start.y, start.z};
            Vector3 end2 = {end.x + 0.03f, end.y, end.z};
            DrawLine3D(start2, end2, border_medium);
            
            Vector3 start3 = {start.x, start.y, start.z + 0.03f};
            Vector3 end3 = {end.x, end.y, end.z + 0.03f};
            DrawLine3D(start3, end3, border_dark);
        }
        
        
        int num_particles = 12; 
        float rotation_speed = time * 1.5f;
        float particle_radius = core::CELL_SIZE * 0.45f;
        
        for (int i = 0; i < num_particles; i++) {
            float angle = (i * 2.0f * PI / num_particles) + rotation_speed;
            float particle_height = 0.4f + 0.3f * sinf(time * 2.5f + i);
            
            Vector3 particle_pos = {
                pos.x + particle_radius * cosf(angle),
                particle_height,
                pos.z + particle_radius * sinf(angle)
            };
            
            
            Color particle_color = {255, 255, 255, static_cast<unsigned char>(200 + 55 * sinf(time * 4.0f + i))};
            DrawCube(particle_pos, 0.05f, 0.05f, 0.05f, particle_color);
            
            
            Color particle_halo = {255, 255, 100, static_cast<unsigned char>(100 + 50 * sinf(time * 4.0f + i))};
            DrawCube(particle_pos, 0.08f, 0.08f, 0.08f, particle_halo);
        }
        
        
        
        float halo_size1 = core::CELL_SIZE * 1.5f;
        float halo_alpha1 = 0.3f + 0.2f * sinf(time * 2.0f);
        Color halo_color1 = {255, 255, 150, static_cast<unsigned char>(halo_alpha1 * 150)};
        
        Vector3 halo_pos1 = {pos.x, 0.003f, pos.z};
        DrawCube(halo_pos1, halo_size1, 0.015f, halo_size1, halo_color1);
        
        
        float halo_size2 = core::CELL_SIZE * 1.1f;
        float halo_alpha2 = 0.5f + 0.4f * sinf(time * 3.0f);
        Color halo_color2 = {255, 255, 0, static_cast<unsigned char>(halo_alpha2 * 200)};
        
        Vector3 halo_pos2 = {pos.x, 0.007f, pos.z};
        DrawCube(halo_pos2, halo_size2, 0.02f, halo_size2, halo_color2);
    }

    std::pair<int, int> SceneRenderer::screen_to_tile_coordinates(const Camera& camera, Vector2 mouse_pos, int, int) {
        
        Ray mouse_ray = GetScreenToWorldRay(mouse_pos, camera);
        
        
        float t = -mouse_ray.position.y / mouse_ray.direction.y;
        
        if (t <= 0) {
            return {-1, -1}; 
        }
        
        Vector3 intersection = {
            mouse_ray.position.x + t * mouse_ray.direction.x,
            0.0f,
            mouse_ray.position.z + t * mouse_ray.direction.z
        };
        
        
        
        
        int tile_x = static_cast<int>(floorf(intersection.x / core::CELL_SIZE + 0.5f));
        int tile_y = static_cast<int>(floorf(intersection.z / core::CELL_SIZE + 0.5f));
        
        return {tile_x, tile_y};
    }

    bool SceneRenderer::is_valid_tile(int x, int y, int grid_width, int grid_height) {
        return x >= 0 && x < grid_width && y >= 0 && y < grid_height;
    }
}