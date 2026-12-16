#pragma once

#include <terrain/Terrain.hpp>

class Unit;

class Lanscape final : public Terrain {
public:
    const char* name() const override { return "plain"; }
    bool is_passable(const Unit&) const override { return true; }
    float get_armor_modifier() const override { return 1; }
    float get_attack_modifier() const override { return 1; }
};