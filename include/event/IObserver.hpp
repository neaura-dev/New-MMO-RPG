#pragma once

class UnitEvent;

class IObserver {
public:
    virtual ~IObserver() = default;
    
    virtual void on_unit_event(UnitEvent& event) = 0;
};