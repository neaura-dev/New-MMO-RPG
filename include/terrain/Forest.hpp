#pragma once

#include <terrain/Terrain.hpp>
#include <unit/Unit.hpp>
#include <unl/units.hpp>

class Forest final : public Terrain {
public:
    bool is_passable(const Unit& unit) const override { return unit.type() != unl::unit_t::melee; }
    float get_armor_modifier() const override { return 1.5; }
    float get_attack_modifier() const override { return 1; }
};