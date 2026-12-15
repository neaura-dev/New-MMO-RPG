#pragma once

#include <unl/events.hpp>
#include <unl/units.hpp>
#include <unl/stats.hpp>

class UnitEvent {
public:
    UnitEvent(unl::event_t t, unl::unit_id i, unl::value_t d)
        : type(t), id(i), damage(d) {}
    UnitEvent(unl::event_t t, unl::unit_id i) : UnitEvent(t, i, 0) {}

    unl::event_t type;
    unl::unit_id id;
    unl::value_t damage;
};