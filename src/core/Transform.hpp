#pragma once

#include <raylib.h>

namespace tfh {

    class Transform final {
    public:
        void SetPosition(Vector3 position) noexcept;
        void SetRotation(Quaternion rotation) noexcept;
        void SetScale(Vector3 scale) noexcept;
        void SetEulerAngles(Vector3 degrees) noexcept;

        void Translate(Vector3 offset) noexcept;
        void Rotate(Quaternion rotation) noexcept;

        [[nodiscard]] Vector3 GetPosition() const noexcept;
        [[nodiscard]] Quaternion GetRotation() const noexcept;
        [[nodiscard]] Vector3 GetScale() const noexcept;

        [[nodiscard]] Vector3 GetForward() const noexcept;
        [[nodiscard]] Vector3 GetRight() const noexcept;
        [[nodiscard]] Vector3 GetUp() const noexcept;

        [[nodiscard]] Matrix GetMatrix() const noexcept;

        void Reset() noexcept;

    private:
        Vector3 m_position{};
        Quaternion m_rotation{0.0f, 0.0f, 0.0f, 1.0f};
        Vector3 m_scale{1.0f, 1.0f, 1.0f};
    };
}