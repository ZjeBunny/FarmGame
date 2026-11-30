#include "CameraController.hpp"
#include "core/Config.hpp"

namespace tfh::graphics{

    CameraController::CameraController()
    : m_camera{
        .position = config::camera::POSITION,
        .target = config::camera::TARGET,
        .up = config::camera::UP,
        .fovy = config::camera::FOVY,
        .projection = config::camera::PROJECTION
    },
    m_moveSpeed{config::camera::MOVE_SPEED},
    m_zoomSpeed{config::camera::ZOOM_SPEED},
    m_rotationSpeed{config::camera::ROTATION_SPEED},
    m_minDistance{config::camera::MIN_DISTANCE},
    m_maxDistance{config::camera::MAX_DISTANCE}
    {}

    void CameraController::Update(float deltaTime){
        HandleMovement(deltaTime);
        HandleZoom();
        HandleRotation(deltaTime);
    }

    void CameraController::HandleMovement(float deltaTime){
        Vector3 forward = Vector3Subtract(
            m_camera.target,
            m_camera.position
        );
        forward.y = 0.0f;
        forward = Vector3Normalize(forward);

        Vector3 right = Vector3CrossProduct(
            forward,
            m_camera.up
        );
        right = Vector3Normalize(right); 
        
        Vector3 direction{};

        if(IsKeyDown(KEY_W)){
            direction= Vector3Add(
                direction,
                forward
            );
        }
        if(IsKeyDown(KEY_S)){
            direction= Vector3Subtract(
                direction,
                forward
            );
        }
        if(IsKeyDown(KEY_D)){
            direction= Vector3Add(
                direction,
                right
            );
        }
        if(IsKeyDown(KEY_A)){
            direction= Vector3Subtract(
                direction,
                right
            );
        }

        if (Vector3LengthSqr(direction) == 0.0f)
        return;

        direction = Vector3Normalize(direction);
        const float multiplier = IsKeyDown(KEY_LEFT_SHIFT) ? 1.5f : 1.0f;

        const float speed = m_moveSpeed * multiplier* deltaTime;
        
        
        const Vector3 displacement = Vector3Scale(direction, speed);

        m_camera.position = Vector3Add(
            m_camera.position,
            displacement
        );

        m_camera.target = Vector3Add(
            m_camera.target,
            displacement
        );
    }



    const Camera3D& CameraController::GetCamera() const noexcept {
        return m_camera;
    }
}