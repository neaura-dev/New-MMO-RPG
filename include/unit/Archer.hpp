#pragma once

#include <unit/RangeUnit.hpp>
#include <unl/units.hpp>

class Archer final : public RangeUnit<Archer> {
public:
    using RangeUnit<Archer>::RangeUnit;

    unl::unit_f family() const noexcept override { return unl::unit_f::kingdom; }
};