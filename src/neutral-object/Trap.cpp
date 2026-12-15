#include <neutral-object/Trap.hpp>
#include <unit/Unit.hpp>

void Trap::interact(Unit &unit) {
    unit.trigger(10);
}