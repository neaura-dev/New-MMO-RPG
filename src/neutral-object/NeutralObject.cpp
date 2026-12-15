#include <neutral-object/NeutralObject.hpp>

void NeutralObject::set_interaction_strategy(std::unique_ptr<IInteractionStrategy> strategy) {
    if (strategy) {
        strategy_ = std::move(strategy);
    }
}