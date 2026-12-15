#include <algorithm>
#include <event/IObservable.hpp>
#include <event/IObserver.hpp>
#include <event/UnitEvent.hpp>

void IObservable::subscribe(const std::shared_ptr<IObserver>& observer) {
    if (observer) observers_.push_back(observer);
}

void IObservable::unsubscribe(const std::shared_ptr<IObserver>& observer) {
    observers_.erase(std::remove_if(observers_.begin(), observers_.end(),
        [&](const std::weak_ptr<IObserver>& item) {
            auto current = item.lock();
            return !current || current == observer;
        }), observers_.end());
}

void IObservable::notify(UnitEvent& event) {
    for (auto it = observers_.begin(); it != observers_.end();) {
        if (auto observer = it->lock()) {
            observer->on_unit_event(event);
            ++it;
        } else {
            it = observers_.erase(it);
        }
    }
}
