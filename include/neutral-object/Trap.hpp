#pragma once

#include <neutral-object/NeutralObject.hpp>

class Unit;

class Trap final : public NeutralObject {
public:
    using NeutralObject::NeutralObject;

    const char* name() const override { return "trap"; }
    void interact(Unit& unit) override; 
};