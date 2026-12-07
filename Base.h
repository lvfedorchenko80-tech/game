#pragma once
#include <vector>
#include <algorithm>
#include "Observer.h"
#include "Unit.h"
#include "Factories.h"

class GameField;

class Base : public IObserver {
private:
    int x_;
    int y_;
    Health health_;
    Armor defenseLevel_;
    int resources_;
    size_t maxUnits_;
    std::vector<Unit*> ownedUnits_;

public:
    Base(int x, int y, int hp, int defense, int startResources, size_t maxUnits);
    ~Base() override;

    Base(const Base&) = delete;
    Base& operator=(const Base&) = delete;

    Unit* createUnit(const UnitFactory& factory, GameField& field, int spawnX, int spawnY);
    void removeUnit(int unitId);

    void onUnitEvent(const UnitEvent& event) override;

    int getX() const { return x_; }
    int getY() const { return y_; }
    size_t getActiveUnitCount() const { return ownedUnits_.size(); }
    size_t getMaxUnits() const { return maxUnits_; }
    int getResources() const { return resources_; }
    const Health& getHealth() const { return health_; }
    const Armor& getDefense() const { return defenseLevel_; }
};
