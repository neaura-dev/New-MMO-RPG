#include <interaction/Handler.hpp>
#include <interaction/GameFacade.hpp>
#include <interaction/Command.hpp>

#include <sstream>
#include <iomanip>
#include <vector>
#include <string>
#include <stdexcept>

namespace {
template <typename Action>
std::string execute_command(GameFacade& facade, Action action) {
    return facade.runCommand(std::make_unique<FunctionCommand>(std::move(action)));
}

bool read_position(const std::string& value, int& x, int& y) {
    auto comma = value.find(',');
    if (comma == std::string::npos) return false;
    try {
        std::size_t a = 0, b = 0;
        x = std::stoi(value.substr(0, comma), &a);
        y = std::stoi(value.substr(comma + 1), &b);
        return a == comma && b == value.size() - comma - 1 && x >= 0 && y >= 0;
    } catch (...) { return false; }
}

bool read_id(const std::string& value, unsigned& id) {
    try {
        std::size_t used = 0;
        int parsed = std::stoi(value, &used);
        if (used != value.size() || parsed < 0) return false;
        id = static_cast<unsigned>(parsed);
        return true;
    } catch (...) { return false; }
}

class UnitHandler final : public Handler {
protected:
    bool execute_if_known(const std::string& input, GameFacade& facade, std::string& result) override {
        std::istringstream in(input);
        std::string action, a, b, c, d, e, f;
        in >> action;
        if (action != "create" && action != "move" && action != "attack" &&
            action != "collect" && action != "heal") return false;

        if (action == "create") {
            std::string type, family, at, coords, extra;
            if (!(in >> a >> type >> b >> family >> c >> coords) ||
                a != "unit" || b != "family" || c != "at" || (in >> extra)) {
                result = "Usage: create unit <type> family <family> at <x>,<y>"; return true;
            }
            int x, y;
            if (!read_position(coords, x, y)) { result = "Invalid coordinates. Example: 2,3"; return true; }
            result = execute_command(facade, [&facade, family, type, x, y] { return facade.createUnit(family, type, x, y); }); return true;
        }
        if (action == "move") {
            std::string id_text, to, coords, extra;
            if (!(in >> a >> id_text >> to >> coords) || a != "unit" || to != "to" || (in >> extra)) {
                result = "Usage: move unit <id> to <x>,<y>"; return true;
            }
            unsigned id; int x, y;
            if (!read_id(id_text, id) || !read_position(coords, x, y)) { result = "Invalid unit ID or coordinates."; return true; }
            result = execute_command(facade, [&facade, id, x, y] { return facade.moveUnit(id, x, y); }); return true;
        }
        if (action == "attack" || action == "heal") {
            std::string first, id1, middle, id2, extra;
            if (!(in >> first >> id1 >> middle >> id2) || first != "unit" ||
                middle != (action == "attack" ? "target" : "target") || (in >> extra)) {
                result = action == "attack" ? "Usage: attack unit <id> target <id>" :
                                               "Usage: heal unit <id> target <id>";
                return true;
            }
            unsigned one, two;
            if (!read_id(id1, one) || !read_id(id2, two)) { result = "Unit IDs must be non-negative integers."; return true; }
            result = action == "attack" ? execute_command(facade, [&facade, one, two] { return facade.attack(one, two); }) : execute_command(facade, [&facade, one, two] { return facade.heal(one, two); });
            return true;
        }
        if (action == "collect") {
            std::string unit_word, id_text, extra;
            if (!(in >> unit_word >> id_text) || unit_word != "unit" || (in >> extra)) {
                result = "Usage: collect unit <id>"; return true;
            }
            unsigned id;
            if (!read_id(id_text, id)) { result = "Invalid unit ID."; return true; }
            result = execute_command(facade, [&facade, id] { return facade.collectResource(id); }); return true;
        }
        return true;
    }
};

class BaseHandler final : public Handler {
protected:
    bool execute_if_known(const std::string& input, GameFacade& facade, std::string& result) override {
        std::istringstream in(input);
        std::string action;
        in >> action;
        const bool queued = action == "queue";
        if (queued && (!(in >> action) || (action != "research" && action != "produce"))) {
            result = "Usage: queue research <upgrade> or queue produce unit <type> family <family> at <x>,<y>";
            return true;
        }
        if (action == "next_turn") {
            std::string extra;
            if (in >> extra) result = "Usage: next_turn";
            else result = execute_command(facade, [&facade] { return facade.nextTurn(); });
            return true;
        }
        if (action != "build" && action != "research" && action != "distribute" && action != "produce")
            return false;

        if (action == "build") {
            std::string type, at, coords, extra;
            if (!(in >> type >> at >> coords) || at != "at" || (in >> extra)) {
                result = "Usage: build <building-type> at <x>,<y>"; return true;
            }
            int x, y;
            if (!read_position(coords, x, y)) { result = "Invalid coordinates."; return true; }
            result = execute_command(facade, [&facade, type, x, y] { return facade.buildBuilding(type, x, y); }); return true;
        }
        if (action == "research") {
            std::string name, extra;
            if (!(in >> name) || (in >> extra)) { result = "Usage: research <upgrade>"; return true; }
            result = execute_command(facade, [&facade, name, queued] {
                return queued ? facade.queueResearch(name) : facade.research(name);
            });
            return true;
        }
        if (action == "distribute") {
            std::string resource, to, building, amount_text, extra;
            if (!(in >> resource >> to >> building >> amount_text) || to != "to" || (in >> extra)) {
                result = "Usage: distribute <resource> to <building> <amount>"; return true;
            }
            int amount;
            try { std::size_t used = 0; amount = std::stoi(amount_text, &used); if (used != amount_text.size()) throw std::invalid_argument("number"); }
            catch (...) { result = "The amount must be an integer."; return true; }
            result = execute_command(facade, [&facade, resource, building, amount] { return facade.distributeResources(resource, building, amount); }); return true;
        }
        if (action == "produce") {
            std::string unit_word, type, family_word, family, at, coords, extra;
            if (!(in >> unit_word >> type >> family_word >> family >> at >> coords) ||
                unit_word != "unit" || family_word != "family" || at != "at" || (in >> extra)) {
                result = "Usage: produce unit <type> family <family> at <x>,<y>"; return true;
            }
            int x, y;
            if (!read_position(coords, x, y)) { result = "Invalid coordinates."; return true; }
            result = execute_command(facade, [&facade, family, type, x, y, queued] {
                return queued ? facade.queueProduction(family, type, x, y) : facade.produceUnit(family, type, x, y);
            });
            return true;
        }
        return true;
    }
};

class SettingsHandler final : public Handler {
protected:
    bool execute_if_known(const std::string& input, GameFacade& facade, std::string& result) override {
        std::istringstream in(input);
        std::string action, type, extra;
        in >> action;
        if (action == "set_logger") {
            std::string filename;
            if (!(in >> type) ||
                (type == "file" && (!(in >> std::quoted(filename)) || filename.empty())) ||
                (in >> extra)) {
                result = "Usage: set_logger <console|null> or set_logger file <filename>";
            } else {
                result = execute_command(facade, [&facade, type, filename] { return facade.setLogger(type, filename); });
            }
            return true;
        }
        if (action == "set_format") {
            if (!(in >> type) || (in >> extra)) {
                result = "Usage: set_format <text|json|csv>";
            } else {
                result = execute_command(facade, [&facade, type] { return facade.setFormat(type); });
            }
            return true;
        }
        if (action == "terrain") {
            std::string at, coords;
            int x, y;
            if (!(in >> type >> at >> coords) || at != "at" || (in >> extra) || !read_position(coords, x, y)) {
                result = "Usage: terrain <plain|forest|swamp> at <x>,<y>";
            } else {
                result = execute_command(facade, [&facade, type, x, y] { return facade.changeTerrain(type, x, y); });
            }
            return true;
        }
        return false;
    }
};

class StatsHandler final : public Handler {
protected:
    bool execute_if_known(const std::string& input, GameFacade& facade, std::string& result) override {
        std::istringstream in(input);
        std::string action, category, extra;
        in >> action;
        if (action != "stats") return false;
        if (in >> category) {
            if (in >> extra || (category != "units" && category != "teams" && category != "buildings" &&
                category != "resources" && category != "research" && category != "progress")) {
                result = "Usage: stats [units|teams|buildings|resources|research|progress]"; return true;
            }
        } else category = "all";
        result = execute_command(facade, [&facade, category] { return facade.getStats(category); }); return true;
    }
};

class SaveCommand final : public Command {
public:
    SaveCommand(GameFacade& facade, std::string filename) : facade_(facade), filename_(std::move(filename)) {}
    std::string execute() override { return facade_.saveGame(filename_); }
private:
    GameFacade& facade_;
    std::string filename_;
};

class LoadCommand final : public Command {
public:
    LoadCommand(GameFacade& facade, std::string filename) : facade_(facade), filename_(std::move(filename)) {}
    std::string execute() override { return facade_.loadGame(filename_); }
private:
    GameFacade& facade_;
    std::string filename_;
};

template <typename FileCommand>
class FileHandler final : public Handler {
public:
    explicit FileHandler(std::string action) : action_(std::move(action)) {}
protected:
    bool execute_if_known(const std::string& input, GameFacade& facade, std::string& result) override {
        std::istringstream in(input);
        std::string action, filename, extra;
        in >> action;
        if (action != action_) return false;
        if (!(in >> std::quoted(filename, '"', '\0')) || filename.empty() || (in >> extra)) {
            result = "Usage: " + action_ + " <filename>";
        } else {
            result = facade.runCommand(std::make_unique<FileCommand>(facade, filename));
        }
        return true;
    }
private:
    std::string action_;
};

class HelpHandler final : public Handler {
protected:
    bool execute_if_known(const std::string& input, GameFacade& facade, std::string& result) override {
        if (input == "help") { result = execute_command(facade, [&facade] { return facade.help(); }); return true; }
        if (input == "demo legacy") {
            result = execute_command(facade, [&facade] { return facade.legacyDemo(); });
            return true;
        }
        if (input.rfind("demo", 0) == 0) {
            result = "Usage: demo legacy";
            return true;
        }
        return false;
    }
};
}

std::string Handler::handle(const std::string& input, GameFacade& facade) {
    std::string result;
    if (execute_if_known(input, facade, result)) return result;
    if (next_) return next_->handle(input, facade);
    return "Unknown command. Type help for a list of commands.";
}

std::unique_ptr<Handler> create_handler_chain() {
    auto units = std::make_unique<UnitHandler>();
    auto base = std::make_unique<BaseHandler>();
    auto stats = std::make_unique<StatsHandler>();
    auto help = std::make_unique<HelpHandler>();
    auto settings = std::make_unique<SettingsHandler>();
    auto save = std::make_unique<FileHandler<SaveCommand>>("save");
    auto load = std::make_unique<FileHandler<LoadCommand>>("load");
    load->set_next(std::move(help));
    save->set_next(std::move(load));
    settings->set_next(std::move(save));
    stats->set_next(std::move(settings));
    base->set_next(std::move(stats));
    units->set_next(std::move(base));
    return units;
}
