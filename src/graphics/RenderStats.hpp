#pragma once

#include <cstddef>

namespace tfh::graphics {

    struct RenderStats {
        std::size_t submittedObjects{};
        std::size_t renderedObjects{};
        std::size_t renderedMeshes{};
        std::size_t renderedTriangles{};
    };
}