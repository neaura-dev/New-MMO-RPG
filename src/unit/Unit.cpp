#include <unit/Unit.hpp>
#include <unl/unl_2d.hpp>
#include <unl/stats.hpp>
#include <event/UnitEvent.hpp>
#include <algorithm>
#include <ostream>

unl::unit_c Unit::unit_counter_ = 0;

Unit::Unit(unl::position_2d pos, unl::health health, unl::armor armor, unl::attack attack)
    : id_(unit_counter_), pos_(pos), health_(health), armor_(armor), attack_(attack) {
    ++unit_counter_;
}

std::ostream& operator<<(std::ostream& out, const Unit& unit) {
    const char* type = "mage";
    if (unit.type() == unl::unit_t::melee) type = "melee";
    if (unit.type() == unl::unit_t::range) type = "range";
    return out << type << " #" << unit.id() << " (HP " << unit.health().value
        << '/' << unit.health().max_value << ')';
}

void Unit::set_pos(unl::position_2d pos) {
    pos_ = pos;
}
void Unit::collect() {
    // Сбор ресурса выполняется посредником и зачисляется на базу.
}

void Unit::trigger(unl::value_t damage) {
    const unl::value_t actual_damage = armor_.reduce_damage(damage);
    health_.decrease(actual_damage);
    UnitEvent damaged(unl::event_t::damaged, id_, actual_damage);
    notify(damaged);
    if (health_.is_zero()) {
        UnitEvent destroyed(unl::event_t::destroyed, id_);
        notify(destroyed);
    }
}

void Unit::empower(unl::stats_t type, unl::value_t amount) {
    switch (type) {
    case unl::stats_t::health:
        health_.max_value += amount;
        health_.increase(amount);
        break;
    case unl::stats_t::armor:
        armor_.value += amount;
        break;
    case unl::stats_t::attack:
        attack_.value += amount;
        break;
    }
}

void Unit::heal() {
    health_.increase(health_.max_value);
}
