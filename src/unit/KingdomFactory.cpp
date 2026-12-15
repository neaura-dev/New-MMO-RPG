#include <memory>

#include <unit/KingdomFactory.hpp>
#include <unit/Knight.hpp>
#include <unit/Archer.hpp>
#include <unit/Cleric.hpp>
#include <unl/unl_2d.hpp>

std::unique_ptr<Unit> KingdomFactory::create_melee_unit(unl::position_2d pos) const {
    return std::make_unique<Knight>(pos);
}

std::unique_ptr<Unit> KingdomFactory::create_range_unit(unl::position_2d pos) const {
    return std::make_unique<Archer>(pos);
}

std::unique_ptr<Unit> KingdomFactory::create_mage_unit(unl::position_2d pos) const {
    return std::make_unique<Cleric>(pos);
}