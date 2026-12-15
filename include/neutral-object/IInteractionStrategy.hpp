#pragma once

class Unit;

class IInteractionStrategy {
public:
    virtual ~IInteractionStrategy() = default;

    virtual void execute(Unit& unit) = 0;
};