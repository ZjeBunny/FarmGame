#pragma once
#include <raylib.h>
#include <vector>
#include "core/Transform.hpp"
#include "RenderComponent.hpp"
#include "RenderCommand.hpp"
#include "RenderStats.hpp"

namespace tfh::graphics {

    class Renderer final {
    public:
        Renderer();

        void BeginFrame(Color background);
        void BeginScene(const Camera3D& camera);
        void Submit(const Transform& transform, const RenderComponent& component);
        void Flush();
        void EndScene();
        void EndFrame();

        [[nodiscard]] const RenderStats& GetStats() const noexcept;

    private:
        void DrawCommand(const RenderCommand& command) const;

        std::vector<RenderCommand> m_renderQueue;
        RenderStats m_stats{};
    };
}