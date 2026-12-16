#pragma once

#include <memory>
#include <iosfwd>
#include <utility>
#include <neutral-object/IInteractionStrategy.hpp>

class IInteractionStrategy;
class Unit;

class NeutralObject {
public:
    NeutralObject(std::unique_ptr<IInteractionStrategy> strategy) : strategy_(std::move(strategy)) {}
    virtual ~NeutralObject() = default;

    void set_interaction_strategy(std::unique_ptr<IInteractionStrategy> strategy);

    virtual const char* name() const = 0;
    friend std::ostream& operator<<(std::ostream& out, const NeutralObject& object);
    virtual void interact(Unit& unit) = 0;

protected:
    std::unique_ptr<IInteractionStrategy> strategy_;
};