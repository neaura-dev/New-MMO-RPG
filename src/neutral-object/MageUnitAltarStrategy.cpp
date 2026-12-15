#include <neutral-object/MageUnitAltarStrategy.hpp>
#include <unit/Unit.hpp>
#include <unl/stats.hpp>

void MageUnitAltarStrategy::execute(Unit &unit){
    unit.empower(unl::stats_t::armor, 1);
}