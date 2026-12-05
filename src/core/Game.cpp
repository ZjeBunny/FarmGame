#include "Game.hpp"
#include "Config.hpp"
#include <cassert>

namespace tfh {

    Game::Game() {
        SetConfigFlags(FLAG_WINDOW_RESIZABLE);

        InitWindow(
            tfh::config::window::WIDTH,
            tfh::config::window::HEIGHT,
            tfh::config::GAME_TITLE
        );

        SetTargetFPS(tfh::config::window::TARGET_FPS);

        m_resourceManager.LoadModel("assets/models/chicken.glb");
        m_resourceManager.LoadModel("assets/models/egg.glb");
    }

    Game::~Game(){
        m_resourceManager.Clear();
        CloseWindow();
    }

    void Game::Run(){
        while (!WindowShouldClose()){
            Update(GetFrameTime());
            Render();
        }
        
    }

    void Game::Update(float deltaTime){
        m_cameraController.Update(deltaTime);
    }

    void Game::Render() {
        BeginDrawing();
            ClearBackground(SKYBLUE);

            BeginMode3D(m_cameraController.GetCamera());
                DrawPlane(Vector3{ 0.0f, 0.0f, 0.0f }, Vector2{50.0f, 50.0f}, GREEN);
                DrawGrid(10,1.0f);

                const Model& chicken = m_resourceManager.GetModel("assets/models/chicken.glb");

                DrawModel(chicken, {0, 0, 0}, 1.0f, GRAY);
                DrawModel(chicken, {3, 0, 0}, 1.0f, WHITE);
                DrawModel(chicken, {6, 0, 0}, 1.0f, BROWN);

            EndMode3D();

            DrawFPS(10, 10);
        EndDrawing();

    }
}