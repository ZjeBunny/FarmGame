#pragma once 
#include <raylib.h>
#include "../graphics/CameraController.hpp"
#include "../resources/ResourceManager.hpp"
#include "../graphics/Renderer.hpp"

namespace tfh{

    class Game final{
        public:
            Game();
            ~Game();

            Game(const Game&) = delete;
            Game& operator=(const Game&) = delete;

            void Run();

        private:
            void Update(float deltaTime);
            void Render();
            graphics::CameraController m_cameraController;
            resources::ResourceManager m_resourceManager;
            graphics::Renderer m_renderer;

            Transform m_chickenTransform1, m_chickenTransform2, m_chickenTransform3;
            graphics::RenderComponent m_chickenRenderCommponent1, m_chickenRenderCommponent2, m_chickenRenderCommponent3;
    };
}