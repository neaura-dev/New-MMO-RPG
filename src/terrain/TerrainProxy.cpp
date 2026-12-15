#include <iostream>

#include <terrain/TerrainProxy.hpp>
#include <unit/Unit.hpp>

bool TerrainProxy::is_passable(const Unit& unit) const {
    if (terrain_.is_passable(unit)) {
        std::cout << "[Terrain] Unit[" << unit.id() << "] can enter this terrain.\n";
        return true;
    }
    std::cout << "[Terrain] Unit[" << unit.id() << "] cannot enter this terrain.\n";
    return false;
}

float TerrainProxy::get_armor_modifier() const {
    float modifier = terrain_.get_armor_modifier();
    if (modifier != 1) {
        std::cout << "[Terrain] Armor modifier: " << modifier << '\n';
    }
    return modifier;
}

float TerrainProxy::get_attack_modifier() const {
    float modifier = terrain_.get_attack_modifier();
    if (modifier != 1) {
        std::cout << "[Terrain] Attack modifier: " << modifier << '\n';
    }
    return modifier;
    
}
