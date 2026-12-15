#include <neutral-object/EnergySource.hpp>
#include <unit/Unit.hpp>

void EnergySource::interact(Unit &unit) {
    unit.heal();
}