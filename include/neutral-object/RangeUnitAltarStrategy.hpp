#pragma once

#include <neutral-object/IInteractionStrategy.hpp>

class Unit;

class RangeUnitAltarStrategy final : public IInteractionStrategy {
public:
    void execute(Unit& unit) override;
};