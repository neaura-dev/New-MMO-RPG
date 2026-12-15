#pragma once

#include <memory>
#include <type_traits>

#include <unit/Unit.hpp>

template <typename Derived>
class CloneableUnit : public Unit {
public:
    using Unit::Unit;
    
    [[nodiscard]] std::unique_ptr<Unit> clone() const override {
        return std::make_unique<Derived>(static_cast<const Derived&>(*this));
    }
};