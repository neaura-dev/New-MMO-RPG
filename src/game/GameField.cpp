#include <memory>
#include <utility>
#include <vector>
#include <algorithm>
#include <stdexcept>

#include <game/GameField.hpp>
#include <unit/UnitFactory.hpp>
#include <unit/Unit.hpp>

GameField::GameField(const GameField& other)
    : size_(other.size_), max_units_(other.max_units_) {
    units_.reserve(other.units_.size());
    for (const auto& unit : other.units_) {
        units_.push_back(unit ? unit->clone() : nullptr);
    }
}

GameField& GameField::operator=(const GameField& other) {
    if (this != &other) {
        GameField tmp(other);

        std::swap(size_, tmp.size_);
        std::swap(max_units_, tmp.max_units_);
        std::swap(units_, tmp.units_);
    }

    return *this;
}

GameField::GameField(GameField&& other) noexcept
    : size_(std::exchange(other.size_, {0, 0})),
    max_units_(std::exchange(other.max_units_, 0)),
    units_(std::move(other.units_)) {}

GameField& GameField::operator=(GameField&& other) noexcept {
    if (this != &other) {
        GameField tmp(std::move(other));

        std::swap(size_, tmp.size_);
        std::swap(max_units_, tmp.max_units_);
        std::swap(units_, tmp.units_);
    }

    return *this;
}

void GameField::add_unit(const UnitFactory& factory, unl::unit_t type, unl::position_2d pos) {
    if (pos.x >= size_.width || pos.y >= size_.height) {
        throw std::out_of_range("Unit coordinates are outside the field.");
    }
    if (units_.size() >= max_units_) {
        throw std::out_of_range("The unit limit has been reached.");
    }
    auto it = std::find_if(
        units_.begin(),
        units_.end(),
        [&pos](const auto& unit) {
            return unit && unit->pos() == pos;
        }
    );
    if (it != units_.end()) {
        throw std::logic_error("The cell is already occupied.");
    }

    std::unique_ptr<Unit> unit;

    switch (type) {
    case unl::unit_t::melee:
        unit = factory.create_melee_unit(pos);
        break;

    case unl::unit_t::range:
        unit = factory.create_range_unit(pos);
        break;

    case unl::unit_t::mage:
        unit = factory.create_mage_unit(pos);
        break;
    }

    units_.push_back(std::move(unit));
}

void GameField::remove_unit(unl::position_2d pos) {
    std::erase_if(
        units_,
        [&pos](const auto& unit) {
            return unit && unit->pos() == pos; 
        }
    );
}

void GameField::remove_unit(unl::unit_id id) {
    std::erase_if(
        units_,
        [&id](const auto& unit) {
            return unit && unit->id() == id; 
        }
    );
}

Unit &GameField::unit(unl::position_2d pos) const {
    auto it = std::find_if(
        units_.begin(),
        units_.end(),
        [&pos](const auto& unit) {
            return unit && unit->pos() == pos;
        }
    );

    if (it == units_.end()) {
        throw std::out_of_range("No unit at this position.");
    }

    return **it;
}

Unit &GameField::unit(unl::unit_id id) const {
    auto it = std::find_if(
        units_.begin(),
        units_.end(),
        [&id](const auto& unit) {
            return unit && unit->id() == id;
        }
    );

    if (it == units_.end()) {
        throw std::out_of_range("No unit with this ID.");
    }

    return **it;
}

bool GameField::is_occupied(unl::position_2d pos) const {
    return std::any_of(units_.begin(), units_.end(), [&pos](const auto& unit) {
        return unit && unit->pos() == pos;
    });
}

bool GameField::can_add_unit(unl::position_2d pos) const {
    return pos.x < size_.width && pos.y < size_.height &&
           units_.size() < max_units_ && !is_occupied(pos);
}
