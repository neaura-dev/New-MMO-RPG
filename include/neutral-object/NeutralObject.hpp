#pragma once

#include <memory>
#include <utility>
#include <neutral-object/IInteractionStrategy.hpp>

class IInteractionStrategy;
class Unit;

class NeutralObject {
public:
    NeutralObject(std::unique_ptr<IInteractionStrategy> strategy) : strategy_(std::move(strategy)) {}
    virtual ~NeutralObject() = default;

    void set_interaction_strategy(std::unique_ptr<IInteractionStrategy> strategy);

    virtual void interact(Unit& unit) = 0;

protected:
    std::unique_ptr<IInteractionStrategy> strategy_;
};