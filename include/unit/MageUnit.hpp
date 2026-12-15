#pragma once

#include <unit/CloneableUnit.hpp>
#include <unl/units.hpp>
#include <unl/unl_2d.hpp>
#include <unl/stats.hpp>

template <typename Derived>
class MageUnit : public CloneableUnit<Derived>{
public:
    MageUnit(unl::position_2d pos)
        : CloneableUnit<Derived>(pos, unl::health(200), unl::armor(15), unl::attack(15)) {}
    
    unl::unit_t type() const noexcept override { return unl::unit_t::mage; }
};