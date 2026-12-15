#include <memory>

#include <unit/DesertFactory.hpp>
#include <unit/Rogue.hpp>
#include <unit/Ranger.hpp>
#include <unit/Ghoul.hpp>
#include <unl/unl_2d.hpp>

std::unique_ptr<Unit> DesertFactory::create_melee_unit(unl::position_2d pos) const {
    return std::make_unique<Rogue>(pos);
}

std::unique_ptr<Unit> DesertFactory::create_range_unit(unl::position_2d pos) const {
    return std::make_unique<Ranger>(pos);
}

std::unique_ptr<Unit> DesertFactory::create_mage_unit(unl::position_2d pos) const {
    return std::make_unique<Ghoul>(pos);
}