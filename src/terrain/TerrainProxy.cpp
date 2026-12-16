#include <terrain/TerrainProxy.hpp>

bool TerrainProxy::is_passable(const Unit& unit) const {
    return terrain_.is_passable(unit);
}

float TerrainProxy::get_armor_modifier() const {
    return terrain_.get_armor_modifier();
}

float TerrainProxy::get_attack_modifier() const {
    return terrain_.get_attack_modifier();
}

