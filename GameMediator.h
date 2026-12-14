#pragma once
#include <string>
#include <memory>
#include <unordered_map>
#include "GameField.h"
#include "Base.h"
#include "Factories.h"

class GameMediator {
private:
    using BuildingPtr = std::unique_ptr<Building>;

    GameField& field_;
    Base& base_;
    std::unordered_map<std::string, std::unique_ptr<UnitFactory>> factories_;

    std::string normalize(const std::string& s) const;
    int getUnitCost(const std::string& unitKey) const;
    int getBuildingCost(const std::string& buildKey) const;
    int getTechCost(const std::string& techKey) const;
    void applyResearchedTechs(Unit* unit) const;

public:
    GameMediator(GameField& field, Base& base);

    std::string createUnit(const std::string& unitType, int x, int y);
    std::string produceUnit(int buildingId, const std::string& unitType, int x, int y);
    std::string moveUnit(int unitId, int newX, int newY);
    std::string attack(int attackerId, int targetId);
    std::string collectResource(int unitId, int x, int y);
    std::string distributeResources(int unitId, int amount);
    std::string heal(int targetUnitId, int healerOrBuildingId);
    std::string buildBuilding(const std::string& buildingType, int x, int y);
    std::string research(const std::string& techName);
    std::string getStats() const;
    std::string nextTurn();
};
