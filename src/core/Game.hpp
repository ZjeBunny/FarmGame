#pragma once 
#include <raylib.h>
#include "../graphics/CameraController.hpp"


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
    };
}