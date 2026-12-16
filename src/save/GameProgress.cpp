#include <interaction/GameFacade.hpp>
#include <algorithm>
#include <sstream>
#include <stdexcept>
#include <utility>

bool GameFacade::validResearch(const std::string& name) {
    return name == "attack_upgrade" || name == "armor_upgrade";
}

std::string GameFacade::queueResearch(const std::string& name) {
    if (!validResearch(name)) return "[ERROR] Unknown research.";
    if (!progress_.currentResearch.empty()) return "[ERROR] Research is already queued.";
    const auto& done = mediator_.base_->researches();
    if (std::find(done.begin(), done.end(), name) != done.end()) return "[ERROR] Research already completed.";
    progress_.currentResearch = name;
    logger_.log({"INFO", "BASE", "Queued research " + name});
    return "[OK] Research queued for the next turn.";
}

std::string GameFacade::queueProduction(const std::string& family, const std::string& type, int x, int y) {
    unl::unit_t category;
    if (!GameMediator::parse_unit_type(type, category)) return "[ERROR] Unknown unit type.";
    try {
        mediator_.factory_for(family);
    } catch (const std::invalid_argument& error) {
        return std::string("[ERROR] ") + error.what();
    }
    const auto size = field_.gf_size();
    if (x < 0 || y < 0 || static_cast<unsigned>(x) >= size.width || static_cast<unsigned>(y) >= size.height) {
        return "[ERROR] Coordinates are outside the field.";
    }
    if (progress_.productionQueue.size() >= 20) return "[ERROR] The production queue is full.";
    progress_.productionQueue.push_back({type, family, {static_cast<unsigned>(x), static_cast<unsigned>(y)}});
    logger_.log({"INFO", "BASE", "Queued production of " + family + ' ' + type});
    return "[OK] Unit queued for production.";
}

std::string GameFacade::nextTurn() {
    if (progress_.turn >= 1000000000) return "[ERROR] The turn limit was reached.";
    std::string result = "[OK] Turn " + std::to_string(++progress_.turn) + '.';
    if (!progress_.currentResearch.empty()) {
        auto name = std::exchange(progress_.currentResearch, {});
        result += '\n' + research(name);
    }
    if (!progress_.productionQueue.empty()) {
        auto order = std::move(progress_.productionQueue.front());
        progress_.productionQueue.pop_front();
        result += '\n' + produceUnit(order.family, order.type, order.position.x, order.position.y);
    }
    return result;
}

std::string GameFacade::progressStats() const {
    std::ostringstream result;
    result << "=== PROGRESS ===\nTurn: " << progress_.turn << "\nResearch: ";
    if (progress_.currentResearch.empty()) result << "none\n";
    else result << progress_.currentResearch << " (0%, completes next turn)\n";
    result << "Production queue: " << progress_.productionQueue.size() << '\n';
    for (const auto& order : progress_.productionQueue) {
        result << order.family << ' ' << order.type << " at " << order.position.x << ',' << order.position.y << '\n';
    }
    return result.str();
}

