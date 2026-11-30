#pragma once 

namespace tfh::config {

    inline constexpr char GAME_TITLE[] = "The Final Harvest";

    namespace window {
        inline constexpr int WIDTH = 1280;
        inline constexpr int HEIGHT = 720;
        inline constexpr int TARGET_FPS = 60;
    }

    namespace camera {
        inline constexpr float MOVE_SPEED = 8.0f;
        inline constexpr float ZOOM_SPEED = 2.0f;
        inline constexpr float ROTATION_SPEED = 90.0f;

        inline constexpr float MIN_DISTANCE = 5.0f;
        inline constexpr float MAX_DISTANCE = 40.0f;

        inline constexpr Vector3 POSITION = Vector3{10.0f, 10.0f, 10.0f};
        inline constexpr Vector3 TARGET = Vector3{0.0f, 0.0f, 0.0f};
        inline constexpr Vector3 UP = Vector3{0.0f, 1.0f, 0.0f};
        inline constexpr float FOVY = 45.0f;
        inline constexpr int PROJECTION = CAMERA_PERSPECTIVE;
    }

    namespace graphics {

    }

    namespace player {

    }

    namespace world {

    }

    namespace farming {

    }

    namespace animals {

    }

    namespace audio {

    }

    namespace gameplay{
        
    }
}