#pragma once

#include <unit/MeleeUnit.hpp>
#include <unl/units.hpp>

class Cannibal final : public MeleeUnit<Cannibal> {
public:
    using MeleeUnit<Cannibal>::MeleeUnit;

    unl::unit_f family() const noexcept override { return unl::unit_f::jungle; }
};