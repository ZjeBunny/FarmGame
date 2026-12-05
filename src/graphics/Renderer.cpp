#include "Renderer.hpp"
#include <raymath.h>

namespace tfh::graphics{

    Renderer::Renderer() {
        m_renderQueue.reserve(1024);
    }

    void Renderer::BeginFrame(Color background){
        m_renderQueue.clear();
        m_stats = {};

        BeginDrawing();

        ClearBackground(background);
    }

    void Renderer::BeginScene(const Camera3D& camera) {
        BeginMode3D(camera);
    }

    void Renderer::Submit(const Transform& transform, const RenderComponent& component){
        if(!component.visible){
            return;
        }

        if(component.model == nullptr){
            return;
        }

        Matrix matrix = transform.GetMatrix();

        RenderCommand renderCommand {
            .model = component.model,
            .tint = component.tint,
            .transform = matrix
        };

        m_renderQueue.emplace_back(renderCommand);
        ++m_stats.submittedObjects;
    }

    void Renderer::DrawCommand(const RenderCommand& command) const {
        Model model = *command.model;

        model.transform = MatrixMultiply(
            model.transform,
            command.transform
        );

        DrawModel(model, {0.0f, 0.0f, 0.0f}, 1.0f, command.tint);
    }

    void Renderer::Flush(){
        for(const RenderCommand& command : m_renderQueue){
            DrawCommand(command);

            ++m_stats.renderedObjects;
            m_stats.renderedMeshes += command.model->meshCount;

            for(int i = 0; i < command.model->meshCount; ++i){
                m_stats.renderedTriangles +=
                    command.model->meshes[i].triangleCount;
            }
        }

        m_renderQueue.clear();
    }

    void Renderer::EndScene(){
        EndMode3D();
    }

    void Renderer::EndFrame(){
        EndDrawing();
    }

    const RenderStats& Renderer::GetStats() const noexcept{
        return m_stats;
    }
}