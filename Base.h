// Base.h
#pragma once
#include <vector>
#include <string>
#include <set>
#include <memory>
#include <algorithm>
#include <ostream>
#include <istream>
#include "Observer.h"
#include "Unit.h"
#include "Factories.h"
#include "Building.h"
#include "ILogger.h"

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
    std::vector<std::unique_ptr<Building>> buildings_;
    std::set<std::string> researchedTechs_;
    std::shared_ptr<ILogger> logger_;

public:
    Base(int x, int y, int hp, int defense, int startResources, size_t maxUnits);
    ~Base() override;

    Base(const Base&) = delete;
    Base& operator=(const Base&) = delete;

    void setLogger(std::shared_ptr<ILogger> logger);

    Unit* createUnit(const UnitFactory& factory, GameField& field, int spawnX, int spawnY);
    void removeUnit(int unitId);
    void clearUnits();

    void onUnitEvent(const UnitEvent& event) override;

    bool spendResources(int amount);
    void addResources(int amount);

    Building* addBuilding(std::unique_ptr<Building> building);
    bool hasBuildingAt(int x, int y) const;
    Building* getBuildingAt(int x, int y) const;
    const std::vector<std::unique_ptr<Building>>& getBuildings() const { return buildings_; }

    void addTech(const std::string& techName);
    bool hasTech(const std::string& techName) const;
    const std::set<std::string>& getTechs() const { return researchedTechs_; }

    int getX() const { return x_; }
    int getY() const { return y_; }
    size_t getActiveUnitCount() const { return ownedUnits_.size(); }
    size_t getMaxUnits() const { return maxUnits_; }
    int getResources() const { return resources_; }
    const Health& getHealth() const { return health_; }
    const Armor& getDefense() const { return defenseLevel_; }
    const std::vector<Unit*>& getOwnedUnits() const { return ownedUnits_; }

    friend std::ostream& operator<<(std::ostream& os, const Base& base);
    static std::unique_ptr<Base> parse(std::istream& is);
};
