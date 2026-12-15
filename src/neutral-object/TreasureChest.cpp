#include <neutral-object/TreasureChest.hpp>
#include <unit/Unit.hpp>

void TreasureChest::interact(Unit &unit) {
    unit.collect();
}
