#pragma once
#include <vector>
#include <string>
#include <ctime>

enum class UnitEventType {
    Created,
    Damaged,
    Destroyed
};

struct UnitEvent {
    UnitEventType type;
    int unitId;
    int damage;
    std::time_t timestamp;
};

class IObserver {
public:
    virtual ~IObserver() = default;
    virtual void onUnitEvent(const UnitEvent& event) = 0;
};

class IObservable {
protected:
    std::vector<IObserver*> observers_;
public:
    virtual ~IObservable() = default;
    void subscribe(IObserver* observer);
    void unsubscribe(IObserver* observer);
    void clearObservers();
protected:
    void notify(const UnitEvent& event);
};

