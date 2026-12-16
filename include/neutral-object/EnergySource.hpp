#pragma once

#include <neutral-object/NeutralObject.hpp>

class Unit;

class EnergySource final : public NeutralObject {
public:
    using NeutralObject::NeutralObject;

    const char* name() const override { return "energy source"; }
    void interact(Unit& unit) override;
};