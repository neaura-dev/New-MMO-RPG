#pragma once

#include <vector>
#include <memory>
#include <string>

#include <terrain/Terrain.hpp>
#include <terrain/Landscape.hpp>
#include <neutral-object/NeutralObject.hpp>
#include <terrain/TerrainProxy.hpp>
#include <unl/unl_2d.hpp>

class NeutralObject;
class LoggingProxy;

std::unique_ptr<Terrain> makeTerrain(const std::string& type);

class TerrainMap {
public:
    TerrainMap(unl::size_2d size) : size_(size) {
        terrains_.resize(size.width * size.height);
        neutral_objects_.resize(size.width * size.height);
        for (auto& terrain : terrains_) terrain = std::make_unique<Lanscape>();
    }

    void set_logger(LoggingProxy& logger) { logger_ = &logger; }
    void set_terrain(unl::position_2d pos, std::unique_ptr<Terrain> terrain);
    TerrainProxy get_terrain(unl::position_2d pos) const;

    void set_neutral_object(unl::position_2d pos, std::unique_ptr<NeutralObject> neutral_object);
    NeutralObject* get_neutral_object(unl::position_2d pos);

    unl::size_2d size() const { return size_; }
    
private:
    friend class GameFacade;
    LoggingProxy* logger_ = nullptr;
    unl::size_2d size_;
    std::vector<std::unique_ptr<Terrain>> terrains_;
    std::vector<std::unique_ptr<NeutralObject>> neutral_objects_;
};