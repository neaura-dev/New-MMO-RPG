#pragma once

#include <unit/MageUnit.hpp>
#include <unl/units.hpp>

class Ghoul final : public MageUnit<Ghoul> {
public:
    using MageUnit<Ghoul>::MageUnit;

    unl::unit_f family() const noexcept override { return unl::unit_f::desert; }
};