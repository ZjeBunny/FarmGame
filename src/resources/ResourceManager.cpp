#include "ResourceManager.hpp"

namespace tfh::resources{

    std::string ResourceManager::NormalizePath(const std::filesystem::path& path){
        return std::filesystem::absolute(path).lexically_normal().generic_string();
    }

    bool ResourceManager::HasModel(const std::filesystem::path& path) const {
        try {
            const std::string key = NormalizePath(path);

            return m_models.contains(key);
        }catch(const std::filesystem::filesystem_error& e){
            TraceLog(LOG_ERROR, "Filesystem error: %s", e.what());

            return false;
        }catch (const std::exception& e) {
            TraceLog(LOG_ERROR, "Unexpected error: %s", e.what());

            return false;
        }
    }

    const Model& ResourceManager::LoadModel(const std::filesystem::path& path){
        std::string key = NormalizePath(path);

        auto [it, inserted] = m_models.try_emplace(key, path);

        if(!it->second.IsValid()){
            m_models.erase(it);

            throw std::runtime_error("Failed to load model: " + key);
        }

        return it->second.GetModel();
    }

    const Model& ResourceManager::GetModel(const std::filesystem::path& path) const {
        std::string key = NormalizePath(path);

        auto it = m_models.find(key);

        if(it == m_models.end()){
            throw std::runtime_error("No model loaded from: " + key);
            
        }else{
            return it->second.GetModel();
        }
    }

    void ResourceManager::UnloadModel(const std::filesystem::path& path) {
        std::string key = NormalizePath(path);

        m_models.erase(key);
    }

    void ResourceManager::Clear() noexcept {
        m_models.clear();
    }

    std::size_t ResourceManager::GetModelCount() const noexcept{
        return m_models.size();
    }
}