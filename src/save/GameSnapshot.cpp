#include <interaction/GameFacade.hpp>
#include <save/SaveFiles.hpp>
#include <resource/Resource.hpp>
#include <neutral-object/Altar.hpp>
#include <neutral-object/EnergySource.hpp>
#include <neutral-object/Trap.hpp>
#include <neutral-object/TreasureChest.hpp>
#include <set>
#include <stdexcept>
#include <utility>

namespace {
constexpr std::array factions{"kingdom", "jungle", "desert"};
constexpr std::array resources{unl::resource_t::wood, unl::resource_t::stone, unl::resource_t::iron};

bool inBounds(unl::position_2d pos, unl::size_2d size) {
    return pos.x < size.width && pos.y < size.height;
}

std::unique_ptr<NeutralObject> makeObject(const std::string& type) {
    if (type == "altar") return std::make_unique<Altar>(nullptr);
    if (type == "chest") return std::make_unique<TreasureChest>(nullptr);
    if (type == "trap") return std::make_unique<Trap>(nullptr);
    if (type == "energy_source") return std::make_unique<EnergySource>(nullptr);
    throw std::runtime_error("Unknown neutral object in the save.");
}

std::string neutralType(const NeutralObject& object) {
    std::string type = object.name();
    return type == "energy source" ? "energy_source" : type;
}
}

GameMemento GameFacade::createMemento() const {
    GameMemento snapshot;
    snapshot.nextUnitId = Unit::unit_counter_;
    for (const auto& unit : field_.units_) {
        const auto hp = unit->health();
        snapshot.units.push_back({unit->id(), static_cast<unsigned>(unit->family()),
            static_cast<unsigned>(unit->type()), unit->pos(), hp.value, hp.max_value,
            unit->armor().value, unit->attack().value});
    }

    const Base& base = *mediator_.base_;
    auto& data = snapshot.base;
    data.hp = base.health_.value;
    data.maxHp = base.health_.max_value;
    data.defense = base.defense_level_;
    data.limit = base.max_units_;
    data.nextBuildingId = base.next_building_id_;
    for (auto type : resources) data.resources[static_cast<unsigned>(type)] = base.resource_count(type);
    data.buildings = base.buildings_;
    for (const auto& item : base.resources_) {
        data.resourceItems.emplace_back(item->id, static_cast<unsigned>(item->type));
    }
    data.completedResearch = base.researches_;

    snapshot.map.size = terrain_.size_;
    for (unsigned y = 0; y < terrain_.size_.height; ++y) {
        for (unsigned x = 0; x < terrain_.size_.width; ++x) {
            const auto index = y * terrain_.size_.width + x;
            snapshot.map.tiles.emplace_back(terrain_.terrains_[index]->name());
            if (const auto* object = terrain_.neutral_objects_[index].get()) {
                const bool used = mediator_.collected_positions_.contains({x, y});
                snapshot.objects.push_back({neutralType(*object), {x, y}, used ? 0u : 1u});
            }
        }
    }
    snapshot.progress = progress_;
    return snapshot;
}

void GameFacade::restore(const GameMemento& snapshot) {
    const auto size = snapshot.map.size;
    const auto& base = snapshot.base;
    if (base.maxHp == 0 || base.hp > base.maxHp || snapshot.units.size() > base.limit || base.nextBuildingId <= 0) {
        throw std::runtime_error("Invalid base attributes in the save.");
    }
    GameField field(size, base.limit);
    TerrainMap terrain(size);
    for (unsigned y = 0; y < size.height; ++y) {
        for (unsigned x = 0; x < size.width; ++x) {
            terrain.set_terrain({x, y}, makeTerrain(snapshot.map.tiles[y * size.width + x]));
        }
    }

    auto baseCandidate = std::make_shared<Base>(unl::health(base.maxHp), base.limit);
    baseCandidate->health_.value = base.hp;
    baseCandidate->defense_level_ = base.defense;
    baseCandidate->next_building_id_ = base.nextBuildingId;
    for (auto type : resources) baseCandidate->resource_stock_[type] = base.resources[static_cast<unsigned>(type)];

    std::set<int> buildingIds;
    for (const auto& building : base.buildings) {
        const auto& type = building.type;
        if ((type != "barracks" && type != "forge" && type != "tower") || building.id < 1 ||
            building.id >= base.nextBuildingId || !inBounds(building.position, size) ||
            !buildingIds.insert(building.id).second || baseCandidate->is_building_at(building.position)) {
            throw std::runtime_error("Invalid building in the save.");
        }
        baseCandidate->buildings_.push_back(building);
    }

    for (const auto& [id, type] : base.resourceItems) {
        baseCandidate->resources_.push_back(std::make_unique<Resource>(id, static_cast<unl::resource_t>(type)));
    }
    std::set<std::string> completed;
    for (const auto& research : base.completedResearch) {
        if (!validResearch(research) || !completed.insert(research).second) {
            throw std::runtime_error("Invalid completed research in the save.");
        }
    }
    baseCandidate->researches_ = base.completedResearch;

    decltype(mediator_.collected_positions_) usedObjects;
    for (const auto& object : snapshot.objects) {
        if (!inBounds(object.position, size) || terrain.get_neutral_object(object.position)) {
            throw std::runtime_error("Invalid neutral object position in the save.");
        }
        terrain.set_neutral_object(object.position, makeObject(object.type));
        if (object.charges == 0) usedObjects.insert({object.position.x, object.position.y});
    }

    GameProgressData progress = snapshot.progress;
    if (progress.turn == 0 || (!progress.currentResearch.empty() &&
        (!validResearch(progress.currentResearch) || completed.contains(progress.currentResearch)))) {
        throw std::runtime_error("Invalid game progress in the save.");
    }
    for (const auto& order : progress.productionQueue) {
        unl::unit_t type;
        if (!GameMediator::parse_unit_type(order.type, type) || !inBounds(order.position, size)) {
            throw std::runtime_error("Invalid production order in the save.");
        }
        mediator_.factory_for(order.family);
    }

    struct CounterGuard {
        unsigned& liveCounter;
        unsigned savedValue;
        ~CounterGuard() { liveCounter = savedValue; }
    } counter{Unit::unit_counter_, Unit::unit_counter_};
    Unit::unit_counter_ = 0;
    std::set<unsigned> unitIds;
    for (const auto& data : snapshot.units) {
        if (data.id >= snapshot.nextUnitId || !unitIds.insert(data.id).second ||
            !field.can_add_unit(data.position) || baseCandidate->is_building_at(data.position) ||
            data.hp == 0 || data.hp > data.maxHp) {
            throw std::runtime_error("Invalid unit in the save.");
        }
        auto& factory = mediator_.factory_for(factions.at(data.family));
        field.add_unit(factory, static_cast<unl::unit_t>(data.type), data.position);
        auto& unit = field.unit(data.position);
        unit.id_ = data.id;
        unit.health_ = unl::health(data.maxHp);
        unit.health_.value = data.hp;
        unit.attack_.value = data.attack;
        unit.armor_.value = data.armor;
        unit.subscribe(baseCandidate);
    }

    field_ = std::move(field);
    terrain_ = std::move(terrain);
    terrain_.set_logger(logger_);
    baseCandidate->attach_field(field_);
    baseCandidate->set_logger(logger_);
    mediator_.base_.swap(baseCandidate);
    mediator_.collected_positions_.swap(usedObjects);
    std::swap(progress_.turn, progress.turn);
    progress_.currentResearch.swap(progress.currentResearch);
    progress_.productionQueue.swap(progress.productionQueue);
    counter.savedValue = snapshot.nextUnitId;
}

std::string GameFacade::saveGame(const std::string& filename) {
    try {
        GameSaver::save(createMemento(), filename);
    } catch (const std::exception& error) {
        logger_.log({"ERROR", "SAVE", error.what()});
        return std::string("[ERROR] ") + error.what();
    }
    logger_.log({"INFO", "SAVE", "Saved game to " + filename});
    return "[OK] Game saved.";
}

std::string GameFacade::loadGame(const std::string& filename) {
    try {
        restore(GameLoader::load(filename));
    } catch (const std::exception& error) {
        logger_.log({"ERROR", "LOAD", error.what()});
        return std::string("[ERROR] ") + error.what();
    }
    logger_.log({"INFO", "LOAD", "Loaded game from " + filename});
    return "[OK] Game loaded.";
}

