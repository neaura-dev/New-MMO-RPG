#include <neutral-object/RangeUnitAltarStrategy.hpp>
#include <unit/Unit.hpp>
#include <unl/stats.hpp>

void RangeUnitAltarStrategy::execute(Unit &unit){
    unit.empower(unl::stats_t::attack, 5);
}