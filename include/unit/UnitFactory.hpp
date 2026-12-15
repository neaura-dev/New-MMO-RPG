#pragma once

#include <memory>

#include <unit/Unit.hpp>
#include <unl/unl_2d.hpp>

class UnitFactory {
public:
    virtual ~UnitFactory() = default;

    [[nodiscard]] virtual std::unique_ptr<Unit> create_melee_unit(unl::position_2d pos) const = 0;
    [[nodiscard]] virtual std::unique_ptr<Unit> create_range_unit(unl::position_2d pos) const = 0;
    [[nodiscard]] virtual std::unique_ptr<Unit> create_mage_unit(unl::position_2d pos) const = 0;
};