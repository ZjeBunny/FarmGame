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
        const Model* chicken = &m_resourceManager.GetModel("assets/models/chicken.glb");

        m_chickenTransform1.SetPosition(Vector3{0.0f, 0.5f, 0.0f});

        m_chickenTransform2.SetPosition(Vector3{0.0f, 1.0f, 3.0f});
        m_chickenTransform2.SetEulerAngles({20.0f, 30.0f, 20.0f});        
        m_chickenTransform2.SetScale(Vector3{0.25f, 0.25f, 0.25f});

        m_chickenTransform3.SetPosition(Vector3{0.0f, 3.0f, 6.0f});
        m_chickenTransform3.SetEulerAngles(Vector3(20.0f, 50.0f , 11.0f));

        m_chickenRenderCommponent1 = {
            .model = chicken,
            .tint = WHITE,
            .visible = true
        };

        m_chickenRenderCommponent2 = {
            .model = chicken,
            .tint = BROWN,
            .visible = true
        };

        m_chickenRenderCommponent3 = {
            .model = chicken,
            .tint = BLACK,
            .visible = true
        };
    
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
        m_renderer.BeginFrame(SKYBLUE);
            m_renderer.BeginScene(m_cameraController.GetCamera());
                DrawPlane(Vector3{ 0.0f, -0.1f, 0.0f }, Vector2{50.0f, 50.0f}, DARKGREEN);
                DrawGrid(100,1.0f);                
                m_renderer.Submit(m_chickenTransform1, m_chickenRenderCommponent1);
                m_renderer.Submit(m_chickenTransform2, m_chickenRenderCommponent2);
                m_renderer.Submit(m_chickenTransform3, m_chickenRenderCommponent3);
                m_renderer.Flush();
            m_renderer.EndScene();

            const auto& stats = m_renderer.GetStats();
            DrawFPS(10, 10);
            DrawText(TextFormat("Objects: %zu", stats.renderedObjects), 10, 35, 20, WHITE);
            DrawText(TextFormat("Meshes: %zu", stats.renderedMeshes), 10, 60, 20, WHITE);
            DrawText(TextFormat("Triangles: %zu", stats.renderedTriangles), 10, 85, 20, WHITE);
        
        m_renderer.EndFrame();

    }
}