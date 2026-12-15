#include <memory>

#include <unit/JungleFactory.hpp>
#include <unit/Cannibal.hpp>
#include <unit/Venomshot.hpp>
#include <unit/Serpent.hpp>
#include <unl/unl_2d.hpp>

std::unique_ptr<Unit> JungleFactory::create_melee_unit(unl::position_2d pos) const {
    return std::make_unique<Cannibal>(pos);
}

std::unique_ptr<Unit> JungleFactory::create_range_unit(unl::position_2d pos) const {
    return std::make_unique<Venomshot>(pos);
}

std::unique_ptr<Unit> JungleFactory::create_mage_unit(unl::position_2d pos) const {
    return std::make_unique<Serpent>(pos);
}