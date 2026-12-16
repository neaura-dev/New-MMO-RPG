#include <sstream>
#include <logging/Logging.hpp>
#include <algorithm>
#include <stdexcept>

#include <base/Base.hpp>
#include <event/UnitEvent.hpp>
#include <unit/UnitFactory.hpp>
#include <unl/units.hpp>
#include <resource/Resource.hpp>
#include <unit/Unit.hpp>
#include <game/GameField.hpp>

Base::Base(unl::health health, unl::unit_c max_units)
    : health_(health), max_units_(max_units), defense_level_(0) {
    // Начальные ресурсы для демонстрации игрового сценария.
    resource_stock_[unl::resource_t::wood] = 200;
    resource_stock_[unl::resource_t::stone] = 150;
    resource_stock_[unl::resource_t::iron] = 100;
}

void Base::attach_field(GameField& field) {
    field_ = &field;
}

void Base::add_resource(std::unique_ptr<Resource> resource) {
    if (resource) {
        add_resources(resource->type, 1);
        resources_.push_back(std::move(resource));
    }
}

Base::~Base() = default;

void Base::create_unit(UnitFactory& factory, unl::position_2d pos, unl::unit_t type) {
    if (!field_) {
        throw std::logic_error("Base::create_unit: GameField is not attached");
    }
    field_->add_unit(factory, type, pos);
    UnitEvent created(unl::event_t::created, field_->unit(pos).id());
    on_unit_event(created);
}

unl::unit_c Base::units_count() const {
    return field_ ? static_cast<unl::unit_c>(field_->size()) : 0;
}

int Base::resource_count(unl::resource_t type) const {
    auto it = resource_stock_.find(type);
    return it == resource_stock_.end() ? 0 : it->second;
}

void Base::add_resources(unl::resource_t type, int amount) {
    if (amount > 0) resource_stock_[type] += amount;
}

bool Base::spend_resources(unl::resource_t type, int amount) {
    if (amount < 0 || resource_count(type) < amount) return false;
    resource_stock_[type] -= amount;
    return true;
}

bool Base::is_building_at(unl::position_2d pos) const {
    return std::any_of(buildings_.begin(), buildings_.end(), [&](const Building& building) {
        return building.position == pos;
    });
}

bool Base::can_build(const std::string& type, unl::position_2d pos) const {
    if (type != "barracks" && type != "forge" && type != "tower") return false;
    if (!field_ || pos.x >= field_->gf_size().width || pos.y >= field_->gf_size().height) return false;
    if (field_->is_occupied(pos)) return false;
    for (const auto& building : buildings_) {
        if (building.position == pos) return false;
    }
    return resource_count(unl::resource_t::wood) >= 30 &&
           resource_count(unl::resource_t::stone) >= 20;
}

bool Base::build(const std::string& type, unl::position_2d pos) {
    if (!can_build(type, pos)) return false;
    // Сначала проверили все условия, затем одновременно списываем ресурсы и добавляем здание.
    resource_stock_[unl::resource_t::wood] -= 30;
    resource_stock_[unl::resource_t::stone] -= 20;
    buildings_.push_back(Building{next_building_id_++, type, pos, {}});
    log_update("built " + type + " #" + std::to_string(buildings_.back().id));
    return true;
}

bool Base::research(const std::string& name) {
    if (name != "attack_upgrade" && name != "armor_upgrade") return false;
    if (std::find(researches_.begin(), researches_.end(), name) != researches_.end()) return false;
    if (resource_count(unl::resource_t::iron) < 40) return false;
    resource_stock_[unl::resource_t::iron] -= 40;
    researches_.push_back(name);
    log_update("completed research " + name);
    return true;
}

bool Base::distribute(unl::resource_t type, const std::string& building, int amount) {
    if (amount <= 0 || resource_count(type) < amount) return false;
    auto it = std::find_if(buildings_.begin(), buildings_.end(), [&](const Building& item) {
        return item.type == building;
    });
    if (it == buildings_.end()) return false;
    resource_stock_[type] -= amount;
    it->stored_resources[type] += amount;
    log_update("transferred " + std::to_string(amount) + " resources to " + building);
    return true;
}

std::ostream& operator<<(std::ostream& out, const Base& base) {
    return out << "Base(HP " << base.health().value << '/' << base.health().max_value
        << ", units " << base.units_count() << '/' << base.max_units() << ')';
}

void Base::log_update(const std::string& message) const {
    if (!logger_) return;
    std::ostringstream text;
    text << *this << ' ' << message;
    logger_->log({"INFO", "BASE", text.str()});
}

void Base::on_unit_event(UnitEvent& event) {
    if (!logger_ || !field_) return;
    switch (event.type) {
    case unl::event_t::created: {
        std::ostringstream text;
        text << "created " << field_->unit(event.id);
        log_update(text.str());
        break;
    }
    case unl::event_t::damaged: {
        std::ostringstream text;
        text << field_->unit(event.id) << " took " << event.damage << " damage";
        logger_->log({"INFO", "COMBAT", text.str()});
        break;
    }
    case unl::event_t::destroyed:
        logger_->log({"ALERT", "COMBAT", "Unit #" + std::to_string(event.id) + " was destroyed"});
        break;
    default: break;
    }
}
