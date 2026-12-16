#pragma once

#include <array>
#include <deque>
#include <string>
#include <vector>
#include <base/Base.hpp>

struct UnitData {
    unsigned id, family, type;
    unl::position_2d position;
    unsigned hp, maxHp, armor, attack;
};

struct BaseData {
    unsigned hp{}, maxHp{}, defense{}, limit{};
    int nextBuildingId{};
    std::array<int, 3> resources{};
    std::vector<Building> buildings;
    std::vector<std::pair<unsigned, unsigned>> resourceItems;
    std::vector<std::string> completedResearch;
};

struct MapData {
    unl::size_2d size;
    std::vector<std::string> tiles;
};

struct NeutralObjectData {
    std::string type;
    unl::position_2d position;
    unsigned charges;
};

struct ProductionOrder {
    std::string type, family;
    unl::position_2d position;
};

struct GameProgressData {
    unsigned turn = 1;
    std::string currentResearch;
    std::deque<ProductionOrder> productionQueue;
};

class GameMemento {
public:
    GameMemento(const GameMemento&) = default;
    GameMemento(GameMemento&&) = default;

private:
    GameMemento() = default;
    unsigned nextUnitId{};
    std::vector<UnitData> units;
    BaseData base;
    MapData map;
    std::vector<NeutralObjectData> objects;
    GameProgressData progress;

    friend class GameFacade;
    friend class GameSaver;
    friend class GameLoader;
};

