#pragma once
#include <raylib.h>

namespace tfh::graphics{

    struct RenderCommand{
        const Model* model{nullptr};
        Color tint{WHITE};
        Matrix transform{};
    };
    
}