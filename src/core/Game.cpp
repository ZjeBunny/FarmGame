#include "Game.hpp"
#include "Config.hpp"

namespace tfh {

    Game::Game() {
        SetConfigFlags(FLAG_WINDOW_RESIZABLE);

        InitWindow(
            tfh::config::window::WIDTH,
            tfh::config::window::HEIGHT,
            tfh::config::GAME_TITLE
        );

        SetTargetFPS(tfh::config::window::TARGET_FPS);
        chicken = LoadModel("assets/models/chicken.glb");
    }

    Game::~Game(){
        UnloadModel(chicken);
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
                DrawModel(chicken, Vector3{ 0.0f , 0.5f, 0.0f}, 1.0f, BROWN);
                DrawModel(chicken, Vector3{0.0f, 0.5f, 5.0f}, 0.5f, WHITE);
                DrawModel(chicken, Vector3{0.0f, 0.5f, 8.0f}, 0.25f, GRAY);
            EndMode3D();

            DrawFPS(10, 10);
        EndDrawing();

    }
}