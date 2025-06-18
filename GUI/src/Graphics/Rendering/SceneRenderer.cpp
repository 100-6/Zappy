#include "Graphics/Rendering/SceneRenderer.hpp"
#include "Core/Types.hpp"
#include <iostream>

namespace zappy::graphics {
    SceneRenderer::SceneRenderer(interfaces::IGameState* game_state) 
        : game_state_(game_state), background_loaded_(false), initialized_(false) {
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
        std::cout << "DEBUG: SceneRenderer détruit" << std::endl;
    }
    
    bool SceneRenderer::initialize() {
        if (initialized_) return true;
        
        load_background_texture();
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
    
    void SceneRenderer::render_scene(const Camera& camera, int grid_width, int grid_height) {
        
        if (!initialized_) {
            initialize();
        }
        
        
        render_background();
        
        
        BeginMode3D(camera);
        {
            render_grid(grid_width, grid_height);
            render_players();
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
                DrawCube(pos, core::CELL_SIZE, 0.2f, core::CELL_SIZE, cell_color);
                DrawCubeWires(pos, core::CELL_SIZE, 0.2f, core::CELL_SIZE, BLACK);
            }
        }
    }
    
    void SceneRenderer::render_players() {
        
        
    }
} 