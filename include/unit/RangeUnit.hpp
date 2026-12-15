#pragma once

#include <unit/CloneableUnit.hpp>
#include <unl/units.hpp>
#include <unl/unl_2d.hpp>
#include <unl/stats.hpp>

template <typename Derived>
class RangeUnit : public CloneableUnit<Derived> {
public:
    RangeUnit(unl::position_2d pos)
        : CloneableUnit<Derived>(pos, unl::health(150), unl::armor(5), unl::attack(30)) {}
    
    unl::unit_t type() const noexcept override { return unl::unit_t::range; }
};