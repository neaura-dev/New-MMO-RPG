#pragma once

#include <unit/MageUnit.hpp>
#include <unl/units.hpp>

class Cleric final : public MageUnit<Cleric> {
public:
    using MageUnit<Cleric>::MageUnit;

    unl::unit_f family() const noexcept override { return unl::unit_f::kingdom; }
};