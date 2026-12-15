#pragma once

#include <unit/MageUnit.hpp>
#include <unl/units.hpp>

class Serpent final : public MageUnit<Serpent> {
public:
    using MageUnit<Serpent>::MageUnit;

    unl::unit_f family() const noexcept override { return unl::unit_f::jungle; }
};