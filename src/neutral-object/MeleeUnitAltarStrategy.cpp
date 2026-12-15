#include <neutral-object/MeleeUnitAltarStrategy.hpp>
#include <unit/Unit.hpp>
#include <unl/stats.hpp>

void MeleeUnitAltarStrategy::execute(Unit &unit){
    unit.empower(unl::stats_t::health, 10);
}