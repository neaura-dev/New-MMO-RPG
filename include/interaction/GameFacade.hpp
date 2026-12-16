#pragma once
#include <memory>
#include <logging/Logging.hpp>
#include <save/GameMemento.hpp>
#include <string>
#include <interaction/GameMediator.hpp>
#include <interaction/Handler.hpp>

class Command;

class GameFacade {
public:
    GameFacade();
    std::string createUnit(const std::string& family, const std::string& type, int x, int y);
    std::string moveUnit(unsigned id, int x, int y);
    std::string attack(unsigned attacker, unsigned target);
    std::string collectResource(unsigned id);
    std::string heal(unsigned healer, unsigned target);
    std::string buildBuilding(const std::string& type, int x, int y);
    std::string research(const std::string& name);
    std::string distributeResources(const std::string& resource, const std::string& building, int amount);
    std::string produceUnit(const std::string& family, const std::string& type, int x, int y);
    std::string getStats(const std::string& category = "all") const;
    std::string help() const;
    std::string legacyDemo();
    std::string runCommand(std::unique_ptr<Command> command);
    std::string setLogger(const std::string& type, const std::string& filename);
    std::string setFormat(const std::string& type);
    std::string changeTerrain(const std::string& type, int x, int y);
    std::string saveGame(const std::string& filename);
    std::string loadGame(const std::string& filename);
    std::string queueResearch(const std::string& name);
    std::string queueProduction(const std::string& family, const std::string& type, int x, int y);
    std::string nextTurn();
    std::string processInput(const std::string& input);
private:
    GameMemento createMemento() const;
    void restore(const GameMemento& snapshot);
    std::string progressStats() const;
    static bool validResearch(const std::string& name);

    GameProgressData progress_;
    LoggingProxy logger_;
    GameField field_;
    TerrainMap terrain_;
    GameMediator mediator_;
    std::unique_ptr<Handler> handlers_;
};
