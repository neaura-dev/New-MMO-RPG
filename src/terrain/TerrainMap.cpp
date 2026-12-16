#include <memory>
#include <utility>
#include <stdexcept>
#include <optional>

#include <terrain/TerrainMap.hpp>
#include <terrain/Forest.hpp>
#include <terrain/Swamp.hpp>
#include <logging/Logging.hpp>

std::unique_ptr<Terrain> makeTerrain(const std::string& type) {
    if (type == "plain") return std::make_unique<Lanscape>();
    if (type == "forest") return std::make_unique<Forest>();
    if (type == "swamp") return std::make_unique<Swamp>();
    throw std::invalid_argument("Unknown terrain. Use plain, forest, or swamp.");
}

void TerrainMap::set_terrain(unl::position_2d pos, std::unique_ptr<Terrain> terrain) {
    if (pos.x >= size_.width || pos.y >= size_.height) {
        throw std::out_of_range("TerrainMap::set_terrain: Terrain is out of TerrainMap");
    }
    unl::size_1d index = size_.width * pos.y + pos.x;
    if (!terrain) throw std::invalid_argument("Terrain is required.");
    const std::string previous = terrains_[index]->name();
    terrains_[index] = std::move(terrain);
    if (logger_ && previous != terrains_[index]->name()) {
        logger_->log({"INFO", "ENV", "Terrain at " + std::to_string(pos.x) + ','
            + std::to_string(pos.y) + " changed to " + terrains_[index]->name()});
    }
}

TerrainProxy TerrainMap::get_terrain(unl::position_2d pos) const {
    if (pos.x >= size_.width || pos.y >= size_.height) {
        throw std::out_of_range("TerrainMap::get_terrain: position is out of TerrainMap");
    }
    unl::size_1d index = size_.width * pos.y + pos.x;
    return TerrainProxy(*terrains_[index]);
}

void TerrainMap::set_neutral_object(unl::position_2d pos, std::unique_ptr<NeutralObject> neutral_object) {
    if (pos.x >= size_.width || pos.y >= size_.height) {
        throw std::out_of_range("TerrainMap::set_neutral_object: NeutralObject is out of TerrainMap");
    }
    unl::size_1d index = size_.width * pos.y + pos.x;
    neutral_objects_[index] = std::move(neutral_object);
}

NeutralObject* TerrainMap::get_neutral_object(unl::position_2d pos) {
    if (pos.x >= size_.width || pos.y >= size_.height) {
        throw std::out_of_range("TerrainMap::get_neutral_object: position is out of TerrainMap");
    }
    unl::size_1d index = size_.width * pos.y + pos.x;
    if (neutral_objects_[index]) {
        return neutral_objects_[index].get();
    }
    return nullptr;
}
