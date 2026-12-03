#pragma once
#include <raylib.h>
#include <filesystem>

namespace tfh::resources{
    
    class ModelResource {
        public:
            explicit ModelResource(
                const std::filesystem::path& path
            );

            ~ModelResource() noexcept;

            ModelResource(const ModelResource&) = delete;
            ModelResource& operator=(const ModelResource&) =delete;
            ModelResource(ModelResource&& other) noexcept;
            ModelResource& operator=(ModelResource&& other) noexcept;

            [[nodiscard]] const Model& GetModel() const noexcept;
            [[nodiscard]] bool IsValid() const noexcept;

        private:
            Model m_model{};
            bool m_loaded{false};
    };
}