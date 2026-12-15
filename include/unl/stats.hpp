#pragma once

#include <cstdint>
#include <algorithm>

namespace unl {
    using value_t = std::uint32_t;

    enum class stats_t {
        health,
        armor,
        attack
    };

    struct health {
        health(value_t v) : value(v), max_value(v) {}

        void increase(value_t diff) {
            value = static_cast<value_t>(std::min<unsigned long long>(max_value, static_cast<unsigned long long>(value) + diff));
        }
        
        void decrease(value_t diff) {
            value = diff >= value ? 0 : value - diff;
        }
        
        bool is_zero() { return value == 0; } 

        value_t value;
        value_t max_value;
    };

    struct armor {
        armor(value_t v) : value(v) {}

        value_t reduce_damage(value_t damage) const {
            return damage > value ? damage - value : 0;
        }

        value_t value;
    };

    struct attack {
        value_t value;
    };
};