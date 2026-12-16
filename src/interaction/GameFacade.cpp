#include <interaction/GameFacade.hpp>
#include <interaction/Command.hpp>
#include <neutral-object/TreasureChest.hpp>
#include <neutral-object/Altar.hpp>
#include <terrain/Forest.hpp>
#include <terrain/Swamp.hpp>
#include <unit/KingdomFactory.hpp>
#include <unit/Unit.hpp>
#include <stdexcept>

GameFacade::GameFacade()
    : field_(unl::size_2d{10, 10}, 20),
      terrain_(unl::size_2d{10, 10}),
      mediator_(field_, terrain_, logger_) {
    terrain_.set_logger(logger_);
    terrain_.set_terrain({8, 8}, std::make_unique<Forest>());
    terrain_.set_terrain({7, 7}, std::make_unique<Swamp>());
    terrain_.set_neutral_object({5, 5}, std::make_unique<Altar>(nullptr));
    terrain_.set_neutral_object({6, 5}, std::make_unique<TreasureChest>(nullptr));
    handlers_ = create_handler_chain();
}

std::string GameFacade::createUnit(const std::string& family, const std::string& type, int x, int y) {
    std::string message;
    bool ok = mediator_.create_unit(family, type, {static_cast<unl::coord_t>(x), static_cast<unl::coord_t>(y)}, message);
    return std::string(ok ? "[OK] " : "[ERROR] ") + message;
}
std::string GameFacade::moveUnit(unsigned id, int x, int y) {
    std::string message;
    bool ok = x >= 0 && y >= 0 && mediator_.move_unit(id, {static_cast<unl::coord_t>(x), static_cast<unl::coord_t>(y)}, message);
    if (x < 0 || y < 0) message = "Coordinates cannot be negative.";
    return std::string(ok ? "[OK] " : "[ERROR] ") + message;
}
std::string GameFacade::attack(unsigned a, unsigned b) {
    std::string message; bool ok = mediator_.attack(a, b, message);
    return std::string(ok ? "[OK] " : "[ERROR] ") + message;
}
std::string GameFacade::collectResource(unsigned id) {
    std::string message; bool ok = mediator_.collect_resource(id, message);
    return std::string(ok ? "[OK] " : "[ERROR] ") + message;
}
std::string GameFacade::heal(unsigned a, unsigned b) {
    std::string message; bool ok = mediator_.heal(a, b, message);
    return std::string(ok ? "[OK] " : "[ERROR] ") + message;
}
std::string GameFacade::buildBuilding(const std::string& type, int x, int y) {
    std::string message;
    bool ok = x >= 0 && y >= 0 && mediator_.build_building(type, {static_cast<unl::coord_t>(x), static_cast<unl::coord_t>(y)}, message);
    if (x < 0 || y < 0) message = "Coordinates cannot be negative.";
    return std::string(ok ? "[OK] " : "[ERROR] ") + message;
}
std::string GameFacade::research(const std::string& name) {
    std::string message; bool ok = mediator_.research(name, message);
    if (ok && progress_.currentResearch == name) progress_.currentResearch.clear();
    return std::string(ok ? "[OK] " : "[ERROR] ") + message;
}
std::string GameFacade::distributeResources(const std::string& resource, const std::string& building, int amount) {
    std::string message; bool ok = mediator_.distribute_resources(resource, building, amount, message);
    return std::string(ok ? "[OK] " : "[ERROR] ") + message;
}
std::string GameFacade::produceUnit(const std::string& family, const std::string& type, int x, int y) {
    std::string message;
    bool ok = x >= 0 && y >= 0 && mediator_.produce_unit(family, type, {static_cast<unl::coord_t>(x), static_cast<unl::coord_t>(y)}, message);
    if (x < 0 || y < 0) message = "Coordinates cannot be negative.";
    return std::string(ok ? "[OK] " : "[ERROR] ") + message;
}
std::string GameFacade::getStats(const std::string& category) const {
    if (category == "progress") return progressStats();
    if (category == "all") return mediator_.stats(category) + progressStats();
    return mediator_.stats(category);
}
std::string GameFacade::help() const { return mediator_.help(); }
std::string GameFacade::runCommand(std::unique_ptr<Command> command) { return command->execute(); }
std::string GameFacade::processInput(const std::string& input) {
    if (!handlers_) return "Command handlers are unavailable.";
    logger_.log({"INFO", "USER", input});
    if (input == "exit") return {};
    auto result = handlers_->handle(input, *this);
    if (result.starts_with("[ERROR]") || result.starts_with("Unknown") ||
        result.starts_with("Usage:") || result.starts_with("Invalid")) {
        logger_.log({"WARNING", "USER", result});
    }
    return result;
}

std::string GameFacade::setLogger(const std::string& type, const std::string& filename) {
    try {
        logger_.setLoggerFromString(type, filename);
        return "[OK] Logger set to " + type + ".";
    } catch (const std::exception& error) {
        return std::string("[ERROR] ") + error.what();
    }
}

std::string GameFacade::setFormat(const std::string& type) {
    try {
        logger_.setFormatterFromString(type);
        return "[OK] Log format set to " + type + ".";
    } catch (const std::exception& error) {
        return std::string("[ERROR] ") + error.what();
    }
}

std::string GameFacade::changeTerrain(const std::string& type, int x, int y) {
    if (x < 0 || y < 0) return "[ERROR] Coordinates cannot be negative.";
    try {
        terrain_.set_terrain({static_cast<unl::coord_t>(x), static_cast<unl::coord_t>(y)}, makeTerrain(type));
        return "[OK] Terrain set to " + type + ".";
    } catch (const std::exception& error) {
        return std::string("[ERROR] ") + error.what();
    }
}

std::string GameFacade::legacyDemo() {
    if (field_.empty()) {
        return "Create at least one unit, then run demo legacy again.";
    }

    GameField copied_field(field_);
    bool independent = true;
    for (const Unit& original : field_) {
        if (&original == &copied_field.unit(original.id())) independent = false;
    }

    // Нулевой лимит позволяет проверить отказ без создания нового объекта и ID.
    GameField limited_field(unl::size_2d{3, 3}, 0);
    KingdomFactory factory;
    bool limit_checked = false;
    try {
        limited_field.add_unit(factory, unl::unit_t::melee, {0, 0});
    } catch (const std::exception&) {
        limit_checked = true;
    }

    std::string result = "Legacy GameField check:\n";
    result += "Units on the main field: " + std::to_string(field_.size()) + "\n";
    result += "Units on the copied field: " + std::to_string(copied_field.size()) + "\n";
    result += "The copied units are independent: ";
    result += independent ? "yes\n" : "no\n";
    result += "Unit limit check: ";
    result += limit_checked ? "Adding a unit beyond the limit was rejected.\n" : "The unit limit check failed.\n";
    return result;
}
