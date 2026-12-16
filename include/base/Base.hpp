#pragma once

#include <vector>
#include <memory>
#include <iosfwd>
#include <map>
#include <string>

#include <event/IObserver.hpp>
#include <unl/stats.hpp>
#include <unl/units.hpp>
#include <unl/unl_2d.hpp>
#include <unl/resources.hpp>

class Resource;
class LoggingProxy;
class Unit;
class UnitEvent;
class UnitFactory;
class GameField;

struct Building {
    int id{};
    std::string type;
    unl::position_2d position{};
    std::map<unl::resource_t, int> stored_resources;
};

class Base : public IObserver {
public:
    Base(unl::health health, unl::unit_c max_units);
    ~Base() override;

    void set_logger(LoggingProxy& logger) { logger_ = &logger; }
    void attach_field(GameField& field);
    void add_resource(std::unique_ptr<Resource> resource);
    void create_unit(UnitFactory& factory, unl::position_2d pos, unl::unit_t type);
    unl::unit_c units_count() const;

    int resource_count(unl::resource_t type) const;
    void add_resources(unl::resource_t type, int amount);
    bool spend_resources(unl::resource_t type, int amount);
    bool can_build(const std::string& type, unl::position_2d pos) const;
    bool is_building_at(unl::position_2d pos) const;
    bool build(const std::string& type, unl::position_2d pos);
    bool research(const std::string& name);
    bool distribute(unl::resource_t type, const std::string& building, int amount);
    const std::vector<Building>& buildings() const noexcept { return buildings_; }
    const std::vector<std::string>& researches() const noexcept { return researches_; }

    void on_unit_event(UnitEvent& event) override;

    unl::health health() const { return health_; }
    unl::unit_c max_units() const { return max_units_; }
    unl::value_t defense_level() const { return defense_level_; }

private:
    friend class GameFacade;
    friend std::ostream& operator<<(std::ostream& out, const Base& base);
    void log_update(const std::string& message) const;
    LoggingProxy* logger_ = nullptr;
    unl::health health_;
    unl::unit_c max_units_;
    unl::value_t defense_level_;
    std::vector<std::unique_ptr<Resource>> resources_;
    GameField* field_{nullptr};
    std::map<unl::resource_t, int> resource_stock_;
    std::vector<Building> buildings_;
    std::vector<std::string> researches_;
    int next_building_id_{1};
};
