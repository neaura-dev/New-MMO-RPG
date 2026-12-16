#pragma once

#include <neutral-object/NeutralObject.hpp>

class Unit;

class TreasureChest final : public NeutralObject {
public:
    using NeutralObject::NeutralObject;
    
    const char* name() const override { return "chest"; }
    void interact(Unit& unit) override;
};