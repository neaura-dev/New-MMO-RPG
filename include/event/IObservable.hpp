#pragma once

#include <memory>
#include <vector>

class IObserver;
class UnitEvent;

class IObservable {
public:
    void subscribe(const std::shared_ptr<IObserver>& observer);
    void unsubscribe(const std::shared_ptr<IObserver>& observer);
    void notify(UnitEvent& event);

private:
    std::vector<std::weak_ptr<IObserver>> observers_;
};