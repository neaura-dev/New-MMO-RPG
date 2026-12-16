#pragma once

#include <save/GameMemento.hpp>

class FileValidator {
public:
    static std::string validatedPayload(const std::string& filename);
};

class GameSaver {
public:
    static void save(const GameMemento& snapshot, const std::string& filename);
private:
    static std::string serialize(const GameMemento& snapshot);
};

class GameLoader {
public:
    static GameMemento load(const std::string& filename);
private:
    static GameMemento deserialize(const std::string& payload);
};

