#pragma once

#include <unit/MeleeUnit.hpp>
#include <unl/units.hpp>

class Rogue final : public MeleeUnit<Rogue> {
public:
    using MeleeUnit<Rogue>::MeleeUnit;

    unl::unit_f family() const noexcept override { return unl::unit_f::desert; }
};