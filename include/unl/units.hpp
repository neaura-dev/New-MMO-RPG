#pragma once

#include <cstdint>

namespace unl {
    using unit_id = std::uint32_t; // Unit id
    using unit_c = std::uint32_t; // Unit counter

    // Unit type
    enum class unit_t {
        melee,
        range,
        mage
    };

    // Unit family
    enum class unit_f {
        kingdom,
        jungle,
        desert
    };
}

