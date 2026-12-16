#pragma once

class Unit;

class Terrain {
public:
    virtual ~Terrain() = default;

    virtual const char* name() const = 0;
    virtual bool is_passable(const Unit& unit) const = 0;
    virtual float get_armor_modifier() const = 0;
    virtual float get_attack_modifier() const = 0;
};