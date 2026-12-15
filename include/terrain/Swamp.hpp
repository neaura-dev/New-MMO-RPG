#pragma once

#include <terrain/Terrain.hpp>

class Unit;

class Swamp final : public Terrain {
public:
    bool is_passable(const Unit&) const override { return true;}
    float get_armor_modifier() const override { return 0.5; }
    float get_attack_modifier() const override { return 0.5; }
};