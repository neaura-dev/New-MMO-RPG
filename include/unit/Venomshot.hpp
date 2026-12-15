#pragma once

#include <unit/RangeUnit.hpp>
#include <unl/units.hpp>

class Venomshot final : public RangeUnit<Venomshot> {
public:
    using RangeUnit<Venomshot>::RangeUnit;

    unl::unit_f family() const noexcept override { return unl::unit_f::jungle; }
};