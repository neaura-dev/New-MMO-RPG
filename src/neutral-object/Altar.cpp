#include <memory>

#include <neutral-object/Altar.hpp>
#include <neutral-object/MeleeUnitAltarStrategy.hpp>
#include <neutral-object/RangeUnitAltarStrategy.hpp>
#include <neutral-object/MageUnitAltarStrategy.hpp>
#include <unit/Unit.hpp>
#include <unl/units.hpp>

void Altar::interact(Unit &unit) {
    std::unique_ptr<IInteractionStrategy> strategy;

    switch (unit.type()) {
    case unl::unit_t::melee:
        strategy = std::make_unique<MeleeUnitAltarStrategy>();
        break;

    case unl::unit_t::range:
        strategy = std::make_unique<RangeUnitAltarStrategy>();
        break;

    case unl::unit_t::mage:
        strategy = std::make_unique<MageUnitAltarStrategy>();
        break;

    default:
        break;
    }

    set_interaction_strategy(std::move(strategy));
    if (strategy_) {
        strategy_->execute(unit);
    }
}
