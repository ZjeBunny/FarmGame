#pragma once
#include <raylib.h>

namespace tfh::graphics{

    struct RenderComponent{
        const Model *model{nullptr};
        Color tint{WHITE};
        bool visible{true};
    };
}