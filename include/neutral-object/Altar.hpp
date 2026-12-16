#pragma once

#include <neutral-object/NeutralObject.hpp>

class Unit;

class Altar final : public NeutralObject {
public:
    using NeutralObject::NeutralObject;

    const char* name() const override { return "altar"; }
    void interact(Unit& unit) override;
};