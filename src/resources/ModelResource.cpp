#include "ModelResource.hpp"
#include <stdexcept>
#include <utility>

namespace tfh::resources {

    ModelResource::ModelResource(const std::filesystem::path& path) {
        if(!std::filesystem::is_regular_file(path)){
            throw std::runtime_error("Model file not found: " + path.string());
        }

        m_model = LoadModel(path.string().c_str());
        m_loaded = IsModelValid(m_model);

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

    ModelResource::ModelResource(ModelResource&& other) noexcept :
        m_model{std::exchange(other.m_model, Model{})},
        m_loaded{std::exchange(other.m_loaded, false)} 
    {}

    ModelResource& ModelResource::operator=(ModelResource&& other) noexcept{
        if(this == &other){
            return *this;
        }

        if(m_loaded){
            UnloadModel(m_model);
        }

        m_model = std::exchange(other.m_model, Model{});
        m_loaded = std::exchange(other.m_loaded, false);

        return *this;
    }

}