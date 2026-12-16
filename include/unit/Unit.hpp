#pragma once

#include <memory>
#include <iosfwd>

#include <unl/units.hpp>
#include <unl/unl_2d.hpp>
#include <unl/stats.hpp>
#include <event/IObservable.hpp>

class InteractiveObject;

class Unit : public IObservable {
public:
    Unit(unl::position_2d pos, unl::health health, unl::armor armor, unl::attack attack);
    virtual ~Unit() = default;
    friend std::ostream& operator<<(std::ostream& out, const Unit& unit);

    [[nodiscard]] virtual std::unique_ptr<Unit> clone() const = 0;

    void collect();
    void trigger(unl::value_t damage);
    void empower(unl::stats_t type, unl::value_t amount);
    void heal();
    [[nodiscard]] bool is_alive() const noexcept { return health_.value > 0; }

    [[nodiscard]] unl::unit_id id() const noexcept { return id_; }

    [[nodiscard]] unl::position_2d pos() const noexcept { return pos_; }

    [[nodiscard]] unl::health health() const noexcept { return health_; }
    [[nodiscard]] unl::armor armor() const noexcept { return armor_; }
    [[nodiscard]] unl::attack attack() const noexcept { return attack_; }

    [[nodiscard]] virtual unl::unit_t type() const noexcept = 0;
    [[nodiscard]] virtual unl::unit_f family() const noexcept = 0;

    void set_pos(unl::position_2d pos);

protected:
    friend class GameFacade;
    static unl::unit_c unit_counter_;
    unl::unit_id id_;
    unl::position_2d pos_;
    unl::health health_;
    unl::armor armor_;
    unl::attack attack_;
};