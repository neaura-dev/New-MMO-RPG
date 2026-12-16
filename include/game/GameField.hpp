#pragma once

#include <memory>
#include <utility>
#include <vector>
#include <cstddef>
#include <iterator>

#include <unl/unl_2d.hpp>
#include <unl/units.hpp>
#include <unit/Unit.hpp>

class UnitFactory;
class Unit;

class GameField {
    using units_t = std::vector<std::unique_ptr<Unit>>;

public:
    class Iterator {
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = Unit;
        using difference_type = std::ptrdiff_t;
        using pointer = Unit*;
        using reference = Unit&;

        Iterator(units_t::iterator it, units_t::iterator end) : it_(it), end_(end) {
            skip_empty();
        }

        reference operator*() const { return **it_; }
        pointer operator->() const { return it_->get(); }

        Iterator& operator++() {
            ++it_;
            skip_empty();
            return *this;
        }

        Iterator operator++(int) {
            Iterator tmp = *this;
            ++*this;
            return tmp;
        }

        friend bool operator==(const Iterator& a, const Iterator& b) noexcept {
            return a.it_ == b.it_;
        }

        friend bool operator!=(const Iterator& a, const Iterator& b) noexcept {
            return !(a == b);
        }
    
    private:
        void skip_empty() {
            while (it_ != end_ && *it_ == nullptr) {
                ++it_;
            }
        }

        units_t::iterator it_;
        units_t::iterator end_;
    };

    Iterator begin() { return Iterator(units_.begin(), units_.end()); }
    Iterator end() { return Iterator(units_.end(), units_.end()); }

    GameField(unl::size_2d size, unl::unit_c max_units)
        : size_(size), max_units_(max_units) {}
    ~GameField() = default;

    GameField(const GameField& other);
    GameField& operator=(const GameField& other);

    GameField(GameField&& other) noexcept;
    GameField& operator=(GameField&& other) noexcept;

    void add_unit(const UnitFactory& factory, unl::unit_t type, unl::position_2d pos);
    void remove_unit(unl::position_2d pos);
    void remove_unit(unl::unit_id id);

    [[nodiscard]] Unit& unit(unl::position_2d pos) const;
    [[nodiscard]] Unit& unit(unl::unit_id id) const;
    
    [[nodiscard]] std::size_t size() const noexcept { return units_.size(); }
    [[nodiscard]] bool empty() const noexcept { return units_.empty(); }
    [[nodiscard]] bool is_occupied(unl::position_2d pos) const;
    [[nodiscard]] bool can_add_unit(unl::position_2d pos) const;

    [[nodiscard]] unl::size_2d gf_size() const noexcept { return size_; }

private:
    friend class GameFacade;
    unl::size_2d size_;
    unl::unit_c max_units_;
    units_t units_;
};