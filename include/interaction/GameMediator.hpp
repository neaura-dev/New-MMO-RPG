#pragma once

#include <memory>
#include <string>
#include <set>
#include <utility>

#include <game/GameField.hpp>
#include <terrain/TerrainMap.hpp>
#include <base/Base.hpp>

class UnitFactory;
class LoggingProxy;

// Посредник координирует поле, базу, фабрики и ландшафт.
class GameMediator {
public:
    GameMediator(GameField& field, TerrainMap& terrain, LoggingProxy& logger);

    bool create_unit(const std::string& family, const std::string& type, unl::position_2d pos, std::string& message);
    bool move_unit(unl::unit_id id, unl::position_2d pos, std::string& message);
    bool attack(unl::unit_id attacker_id, unl::unit_id target_id, std::string& message);
    bool collect_resource(unl::unit_id id, std::string& message);
    bool heal(unl::unit_id healer_id, unl::unit_id target_id, std::string& message);
    bool build_building(const std::string& type, unl::position_2d pos, std::string& message);
    bool research(const std::string& name, std::string& message);
    bool distribute_resources(const std::string& resource, const std::string& building, int amount, std::string& message);
    bool produce_unit(const std::string& family, const std::string& type, unl::position_2d pos, std::string& message);
    std::string stats(const std::string& category = "all") const;
    std::string help() const;

private:
    friend class GameFacade;
    UnitFactory& factory_for(const std::string& family) const;
    static bool parse_unit_type(const std::string& name, unl::unit_t& type);
    static bool parse_resource(const std::string& name, unl::resource_t& type);

    LoggingProxy& logger_;
    GameField& field_;
    TerrainMap& terrain_;
    std::shared_ptr<Base> base_;
    std::set<std::pair<unl::coord_t, unl::coord_t>> collected_positions_;
};
