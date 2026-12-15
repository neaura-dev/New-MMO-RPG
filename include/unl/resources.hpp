#pragma once

#include <cstdint>

namespace unl {
    using resource_id = std::uint32_t;

    enum class resource_t {
        wood,
        stone,
        iron
    };
}