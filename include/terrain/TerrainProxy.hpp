#pragma once

#include <memory>

#include <terrain/Terrain.hpp>

class Unit;

class TerrainProxy final : public Terrain {
public:
    TerrainProxy(const Terrain& terrain) : terrain_(terrain) {};
    const char* name() const override { return terrain_.name(); }
    bool is_passable(const Unit& unit) const override;
    float get_armor_modifier() const override;
    float get_attack_modifier() const override;
    
private:
    const Terrain& terrain_;
};
