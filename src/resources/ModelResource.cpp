#include "ModelResource.hpp"
#include <stdexcept>

namespace tfh::resources {

    ModelResource::ModelResource(const std::filesystem::path& path) {
        if(std::filesystem::is_regular_file(path)){
            m_model = LoadModel(path.string().c_str());
            m_loaded = IsModelValid(m_model);
        }
        
        if(!m_loaded){
            UnloadModel(m_model);

            throw std::runtime_error("Failed to load model: " + path.string());
        }
    }

    ModelResource::~ModelResource() noexcept{
        if(m_loaded){
            UnloadModel(m_model);
        }
    }

    const Model& ModelResource::GetModel() const noexcept{
        return m_model;
    }

    bool ModelResource::IsValid() const noexcept{
        return m_loaded;
    }
}