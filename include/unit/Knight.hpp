#pragma once

#include <unit/MeleeUnit.hpp>
#include <unl/units.hpp>

class Knight final : public MeleeUnit<Knight> {
public:
    using MeleeUnit<Knight>::MeleeUnit;

    unl::unit_f family() const noexcept override { return unl::unit_f::kingdom; }
};