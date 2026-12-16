#include <interaction/GameMediator.hpp>
#include <logging/Logging.hpp>
#include <array>
#include <sstream>
#include <stdexcept>
#include <unit/Unit.hpp>
#include <unit/UnitFactory.hpp>
#include <unit/KingdomFactory.hpp>
#include <unit/JungleFactory.hpp>
#include <unit/DesertFactory.hpp>
#include <neutral-object/NeutralObject.hpp>

GameMediator::GameMediator(GameField& field, TerrainMap& terrain, LoggingProxy& logger)
    : logger_(logger), field_(field), terrain_(terrain), base_(std::make_shared<Base>(unl::health(1000), 20)) {
    base_->attach_field(field_);
    base_->set_logger(logger_);
}

UnitFactory& GameMediator::factory_for(const std::string& family) const {
    static KingdomFactory kingdom;
    static JungleFactory jungle;
    static DesertFactory desert;
    if (family == "kingdom") return kingdom;
    if (family == "jungle") return jungle;
    if (family == "desert") return desert;
    throw std::invalid_argument("Unknown team. Use kingdom, jungle, or desert.");
}

bool GameMediator::parse_unit_type(const std::string& name, unl::unit_t& type) {
    if (name == "melee") { type = unl::unit_t::melee; return true; }
    if (name == "range") { type = unl::unit_t::range; return true; }
    if (name == "mage") { type = unl::unit_t::mage; return true; }
    return false;
}

bool GameMediator::parse_resource(const std::string& name, unl::resource_t& type) {
    if (name == "wood") { type = unl::resource_t::wood; return true; }
    if (name == "stone") { type = unl::resource_t::stone; return true; }
    if (name == "iron") { type = unl::resource_t::iron; return true; }
    return false;
}

bool GameMediator::create_unit(const std::string& family, const std::string& type_name,
                               unl::position_2d pos, std::string& message) {
    unl::unit_t type;
    if (!parse_unit_type(type_name, type)) {
        message = "Unknown unit type. Use melee, range, or mage."; return false;
    }
    if (base_->units_count() >= base_->max_units() || !field_.can_add_unit(pos) || base_->is_building_at(pos)) {
        message = "Cannot create a unit. Check the coordinates, cell occupancy, and unit limit."; return false;
    }
    try {
        base_->create_unit(factory_for(family), pos, type);
        Unit& created = field_.unit(pos);
        created.subscribe(base_);
        message = "Created unit ID " + std::to_string(created.id()) + ".";
        return true;
    } catch (const std::exception& error) { message = error.what(); return false; }
}

bool GameMediator::move_unit(unl::unit_id id, unl::position_2d pos, std::string& message) {
    try {
        Unit& unit = field_.unit(id);
        if (unit.pos() == pos) { message = "The unit is already in this cell."; return true; }
        const auto size = field_.gf_size();
        if (pos.x >= size.width || pos.y >= size.height) { message = "Coordinates are outside the field."; return false; }
        if (field_.is_occupied(pos) || base_->is_building_at(pos)) { message = "The cell is already occupied."; return false; }
        if (!terrain_.get_terrain(pos).is_passable(unit)) {
            message = "The unit cannot enter this terrain."; return false;
        }
        unit.set_pos(pos);
        std::ostringstream movement;
        movement << unit << " moved to (" << pos.x << ',' << pos.y << ')';
        logger_.log({"INFO", "UNIT", movement.str()});
        message = "Unit moved.";
        return true;
    } catch (const std::exception& error) { message = error.what(); return false; }
}

bool GameMediator::attack(unl::unit_id attacker_id, unl::unit_id target_id, std::string& message) {
    if (attacker_id == target_id) { message = "A unit cannot attack itself."; return false; }
    try {
        Unit& attacker = field_.unit(attacker_id);
        Unit& target = field_.unit(target_id);
        std::ostringstream action;
        action << attacker << " attacked unit #" << target.id();
        logger_.log({"INFO", "UNIT", action.str()});
        target.trigger(attacker.attack().value); // Броня учитывается один раз в Unit::trigger.
        const auto remaining = target.health().value;
        if (remaining == 0) {
            field_.remove_unit(target_id);
            message = "Attack complete. Unit " + std::to_string(target_id) + " was destroyed.";
        } else message = "Attack complete. Target health: " + std::to_string(remaining) + ".";
        return true;
    } catch (const std::exception& error) { message = error.what(); return false; }
}

bool GameMediator::collect_resource(unl::unit_id id, std::string& message) {
    try {
        Unit& unit = field_.unit(id);
        const auto pos = unit.pos();
        const auto key = std::make_pair(pos.x, pos.y);
        if (collected_positions_.count(key)) { message = "The resource in this cell has already been collected."; return false; }
        NeutralObject* object = terrain_.get_neutral_object(pos);
        if (!object) { message = "There is no neutral object in the unit's cell."; return false; }
        object->interact(unit);
        base_->add_resources(unl::resource_t::wood, 10);
        collected_positions_.insert(key);
        std::ostringstream action;
        action << unit << " activated " << *object << " and collected 10 wood";
        logger_.log({"INFO", "ENV", action.str()});
        logger_.log({"INFO", "UNIT", "Unit #" + std::to_string(unit.id()) + " collected 10 wood"});
        if (!unit.is_alive()) field_.remove_unit(id);
        message = "Collected 10 wood.";
        return true;
    } catch (const std::exception& error) { message = error.what(); return false; }
}

bool GameMediator::heal(unl::unit_id healer_id, unl::unit_id target_id, std::string& message) {
    try {
        Unit& healer = field_.unit(healer_id);
        Unit& target = field_.unit(target_id);
        (void)healer;
        if (target.health().value == target.health().max_value) {
            message = "The target is already at full health."; return false;
        }
        target.heal();
        std::ostringstream action;
        action << healer << " healed unit #" << target.id();
        logger_.log({"INFO", "UNIT", action.str()});
        message = "Restored health for unit " + std::to_string(target_id) + ".";
        return true;
    } catch (const std::exception& error) { message = error.what(); return false; }
}

bool GameMediator::build_building(const std::string& type, unl::position_2d pos, std::string& message) {
    if (!base_->build(type, pos)) {
        message = "Cannot build. Check the building type, coordinates, cell occupancy, and resources."; return false;
    }
    message = "Built " + type + "."; return true;
}

bool GameMediator::research(const std::string& name, std::string& message) {
    if (!base_->research(name)) {
        message = "Cannot research this upgrade. It may be unknown, already completed, or too expensive."; return false;
    }
    for (Unit& unit : field_) {
        if (name == "attack_upgrade") unit.empower(unl::stats_t::attack, 5);
        if (name == "armor_upgrade") unit.empower(unl::stats_t::armor, 5);
    }
    message = "Research completed: " + name + ". The bonus was applied once."; return true;
}

bool GameMediator::distribute_resources(const std::string& resource, const std::string& building,
                                        int amount, std::string& message) {
    unl::resource_t type;
    if (!parse_resource(resource, type)) { message = "Unknown resource. Use wood, stone, or iron."; return false; }
    if (!base_->distribute(type, building, amount)) {
        message = "Cannot transfer resources. Check the building, amount, and available stock."; return false;
    }
    message = "Resources transferred to the building."; return true;
}

bool GameMediator::produce_unit(const std::string& family, const std::string& type,
                                unl::position_2d pos, std::string& message) {
    unl::unit_t parsed;
    if (!parse_unit_type(type, parsed)) { message = "Unknown unit type."; return false; }
    try {
        UnitFactory& factory = factory_for(family);
        bool has_barracks = false;
        for (const auto& building : base_->buildings()) {
            if (building.type == "barracks") has_barracks = true;
        }
        if (!has_barracks) { message = "Build barracks before producing units."; return false; }
        if (base_->units_count() >= base_->max_units() || !field_.can_add_unit(pos) || base_->is_building_at(pos)) {
            message = "The cell is unavailable or the unit limit has been reached."; return false;
        }
        if (base_->resource_count(unl::resource_t::wood) < 20 ||
            base_->resource_count(unl::resource_t::iron) < 10) {
            message = "Producing a unit requires 20 wood and 10 iron."; return false;
        }
        base_->spend_resources(unl::resource_t::wood, 20);
        base_->spend_resources(unl::resource_t::iron, 10);
        base_->create_unit(factory, pos, parsed);
        Unit& created = field_.unit(pos);
        created.subscribe(base_);
        message = "Produced unit ID " + std::to_string(created.id()) + ".";
        return true;
    } catch (const std::exception& error) { message = error.what(); return false; }
}

std::string GameMediator::stats(const std::string& category) const {
    auto type_name = [](unl::unit_t type) {
        switch (type) {
        case unl::unit_t::melee: return std::string("melee");
        case unl::unit_t::range: return std::string("range");
        case unl::unit_t::mage: return std::string("mage");
        }
        return std::string("unknown");
    };
    auto resource_name = [](unl::resource_t resource) {
        switch (resource) {
        case unl::resource_t::wood: return std::string("wood");
        case unl::resource_t::stone: return std::string("stone");
        case unl::resource_t::iron: return std::string("iron");
        }
        return std::string("unknown");
    };
    auto family_name = [](unl::unit_f family) {
        switch (family) {
        case unl::unit_f::kingdom: return std::string("kingdom");
        case unl::unit_f::jungle: return std::string("jungle");
        case unl::unit_f::desert: return std::string("desert");
        }
        return std::string("unknown");
    };
    std::ostringstream out;
    if (category == "all") {
        out << "=== BASE ===\nHealth: " << base_->health().value
            << " | Units: " << base_->units_count() << '/' << base_->max_units() << "\n";
    }
    if (category == "all" || category == "units") {
        out << "=== UNITS ===\n";
        for (const Unit& unit : field_) {
            out << "ID " << unit.id() << " | team " << family_name(unit.family())
                << " | type " << type_name(unit.type()) << " | pos "
                << unit.pos().x << ',' << unit.pos().y << " | HP "
                << unit.health().value << '/' << unit.health().max_value
                << " | armor " << unit.armor().value << " | attack " << unit.attack().value << '\n';
        }
        out << "Total: " << base_->units_count() << '/' << base_->max_units() << "\n";
    }
    if (category == "all" || category == "teams") {
        const std::array teams{unl::unit_f::kingdom, unl::unit_f::jungle, unl::unit_f::desert};
        out << "=== TEAMS ===\n";
        for (auto team : teams) {
            out << family_name(team) << ":";
            bool has_units = false;
            for (const Unit& unit : field_) {
                if (unit.family() == team) {
                    out << " #" << unit.id();
                    has_units = true;
                }
            }
            if (!has_units) out << " no units";
            out << '\n';
        }
    }
    if (category == "all" || category == "buildings") {
        out << "=== BUILDINGS ===\n";
        for (const auto& b : base_->buildings()) {
            out << "ID " << b.id << " | " << b.type << " | " << b.position.x << ',' << b.position.y;
            for (const auto& [resource, amount] : b.stored_resources)
                out << " | " << resource_name(resource) << ": " << amount;
            out << '\n';
        }
        if (base_->buildings().empty()) out << "No buildings yet.\n";
    }
    if (category == "all" || category == "resources")
        out << "=== RESOURCES ===\nwood: " << base_->resource_count(unl::resource_t::wood)
            << "\nstone: " << base_->resource_count(unl::resource_t::stone)
            << "\niron: " << base_->resource_count(unl::resource_t::iron) << '\n';
    if (category == "all" || category == "research") {
        out << "=== RESEARCH ===\n";
        for (const auto& r : base_->researches()) out << r << '\n';
        if (base_->researches().empty()) out << "No completed research yet.\n";
    }
    return out.str();
}

std::string GameMediator::help() const {
    return "Commands:\n"
        " create unit <melee|range|mage> family <kingdom|jungle|desert> at <x>,<y>\n"
        " move unit <id> to <x>,<y>\n attack unit <id> target <id>\n"
        " collect unit <id>\n heal unit <id> target <id>\n"
        " build <barracks|forge|tower> at <x>,<y>\n"
        " research <attack_upgrade|armor_upgrade>\n"
        " distribute <wood|stone|iron> to <building-type> <amount>\n"
        " produce unit <melee|range|mage> family <kingdom|jungle|desert> at <x>,<y>\n"
        " stats [units|teams|buildings|resources|research|progress]\n demo legacy\n help, exit\n"
        " set_logger <console|null> or set_logger file <filename>\n"
        " set_format <text|json|csv>\n"
        " terrain <plain|forest|swamp> at <x>,<y>\n"
        " save <filename>\n load <filename>\n"
        " queue research <upgrade>\n queue produce unit <type> family <family> at <x>,<y>\n next_turn\n"
        "Separate multiple commands with a semicolon (;). Example: stats teams; stats units\n"
        "Starting resources: 200 wood, 150 stone, 100 iron.\n";
}
