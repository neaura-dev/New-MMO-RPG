#pragma once

#include <neutral-object/NeutralObject.hpp>

class Unit;

class Altar final : public NeutralObject {
public:
    using NeutralObject::NeutralObject;

    void interact(Unit& unit) override;
};