#pragma once

#include <unit/CloneableUnit.hpp>
#include <unl/units.hpp>
#include <unl/unl_2d.hpp>
#include <unl/stats.hpp>

template <typename Derived>
class MeleeUnit : public CloneableUnit<Derived> {
public:
    MeleeUnit(unl::position_2d pos)
        : CloneableUnit<Derived>(pos, unl::health(300), unl::armor(10), unl::attack(20)) {}
    
    unl::unit_t type() const noexcept override { return unl::unit_t::melee; }
};