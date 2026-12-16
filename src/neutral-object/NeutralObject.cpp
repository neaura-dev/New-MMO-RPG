#include <neutral-object/NeutralObject.hpp>
#include <ostream>

std::ostream& operator<<(std::ostream& out, const NeutralObject& object) {
    return out << object.name();
}

void NeutralObject::set_interaction_strategy(std::unique_ptr<IInteractionStrategy> strategy) {
    if (strategy) {
        strategy_ = std::move(strategy);
    }
}