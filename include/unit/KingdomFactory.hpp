#pragma once

#include <memory>

#include <unit/UnitFactory.hpp>

class KingdomFactory : public UnitFactory {
public:
    [[nodiscard]] std::unique_ptr<Unit> create_melee_unit(unl::position_2d pos) const override;
    [[nodiscard]] std::unique_ptr<Unit> create_range_unit(unl::position_2d pos) const override;
    [[nodiscard]] std::unique_ptr<Unit> create_mage_unit(unl::position_2d pos) const override;
};