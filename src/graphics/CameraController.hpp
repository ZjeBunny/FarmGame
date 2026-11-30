#pragma once
#include <raylib.h>
#include <raymath.h>

namespace tfh::graphics{

    class CameraController final{
        public:
            CameraController();

            void Update(float deltaTime);

            void SetTarget(Vector3 target);
            void SetPosition(Vector3 position);

            [[nodiscard]] const Camera3D& GetCamera() const noexcept;

        private:
            Camera3D m_camera{};
            float m_moveSpeed{};
            float m_zoomSpeed{};
            float m_rotationSpeed{};
            float m_minDistance{};
            float m_maxDistance{};

            void HandleMovement(float deltaTime);
            void HandleZoom();
            void HandleRotation(float deltaTime);

    };
}