#pragma once

#include <unit/RangeUnit.hpp>
#include <unl/units.hpp>

class Ranger final : public RangeUnit<Ranger> {
public:
    using RangeUnit<Ranger>::RangeUnit;

    unl::unit_f family() const noexcept override { return unl::unit_f::desert; }
};