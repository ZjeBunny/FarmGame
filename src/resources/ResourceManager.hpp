#pragma once 
#include "ModelResource.hpp"

#include <filesystem>
#include <unordered_map>
#include <cstddef>
#include <string>

namespace tfh::resources{

    class ResourceManager final {
        public:
            ResourceManager() = default;
            ~ResourceManager() = default;

            ResourceManager(const ResourceManager&) = delete;
            ResourceManager& operator=(const ResourceManager& ) = delete;

            const Model& LoadModel(const std::filesystem::path& path);
            [[nodiscard]] const Model& GetModel(const std::filesystem::path& path) const;
            [[nodiscard]] bool HasModel(const std::filesystem::path& path) const;
            [[nodiscard]] std::size_t GetModelCount() const noexcept;
            void UnloadModel(const std::filesystem::path& path);

            void Clear() noexcept;
        private:
            std::unordered_map<std::string, ModelResource> m_models;

            [[nodiscard]] static std::string NormalizePath(const std::filesystem::path& path);

    };
}