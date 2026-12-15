#pragma once

#include <cstdint>

#include <unl/unl_1d.hpp>

namespace unl {
    using coord_t = std::uint32_t;

    struct position_2d {
        coord_t x{};
        coord_t y{};

        friend bool operator==(const position_2d&, const position_2d&) = default;
    };

    struct size_2d {
        size_1d width{};
        size_1d height{};

        size_t get_area() {
            return width * height;
        }

        friend bool operator==(const size_2d&, const size_2d&) = default;
    };

    inline size_t get_area(const size_2d& size) {
        return size.width * size.height;
    }
}