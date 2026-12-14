#include "Base.h"
#include "GameField.h"
#include <iostream>

Base::Base(int x, int y, int hp, int defense, int startResources, size_t maxUnits)
    : x_(x), y_(y), health_(hp), defenseLevel_(defense),
    resources_(startResources), maxUnits_(maxUnits) {
}

Base::~Base() {
    clearUnits();
}

void Base::clearUnits() {
    for (Unit* u : ownedUnits_) {
        if (u) u->unsubscribe(this);
    }
    ownedUnits_.clear();
}

Unit* Base::createUnit(const UnitFactory& factory, GameField& field, int spawnX, int spawnY) {
    if (ownedUnits_.size() >= maxUnits_) {
        std::cout << "[База] Отказ: достигнут лимит юнитов базы (" << maxUnits_ << ").\n";
        return nullptr;
    }
    if (spawnX == x_ && spawnY == y_) {
        std::cout << "[База] Отказ: нельзя создать юнита поверх самой базы.\n";
        return nullptr;
    }

    Unit* unit = factory.createUnit(spawnX, spawnY);
    if (!unit) return nullptr;

    if (!field.addUnit(unit, spawnX, spawnY)) {
        delete unit;
        std::cout << "[База] Отказ: клетка (" << spawnX << "," << spawnY << ") недоступна.\n";
        return nullptr;
    }

    unit->subscribe(this);
    ownedUnits_.push_back(unit);
    unit->notifyCreated();
    return unit;
}

void Base::removeUnit(int unitId) {
    auto it = std::find_if(ownedUnits_.begin(), ownedUnits_.end(),
        [unitId](Unit* u) { return u && u->getId() == unitId; });

    if (it != ownedUnits_.end()) {
        (*it)->unsubscribe(this);
        ownedUnits_.erase(it);
    }
}

void Base::onUnitEvent(const UnitEvent& event) {
    if (event.type == UnitEventType::Created) {
        std::cout << "[База -> Наблюдатель] Зарегистрирован новый юнит ID=" << event.unitId
            << ". Активных юнитов: " << ownedUnits_.size() << "/" << maxUnits_ << "\n";
    }
    else if (event.type == UnitEventType::Damaged) {
        std::cout << "[База -> Наблюдатель] Юнит ID=" << event.unitId
            << " получил урон: " << event.damage << "\n";
    }
    else if (event.type == UnitEventType::Destroyed) {
        size_t before = ownedUnits_.size();
        removeUnit(event.unitId);
        if (ownedUnits_.size() < before) {
            std::cout << "[База -> Наблюдатель] Юнит ID=" << event.unitId
                << " погиб. Лимит освобождён (" << ownedUnits_.size()
                << "/" << maxUnits_ << ").\n";
        }
    }
}

bool Base::spendResources(int amount) {
    if (amount < 0 || resources_ < amount) return false;
    resources_ -= amount;
    return true;
}

void Base::addResources(int amount) {
    if (amount > 0) resources_ += amount;
}

Building* Base::addBuilding(std::unique_ptr<Building> building) {
    if (!building) return nullptr;
    Building* ptr = building.get();
    buildings_.push_back(std::move(building));
    return ptr;
}

bool Base::hasBuildingAt(int x, int y) const {
    return getBuildingAt(x, y) != nullptr;
}

Building* Base::getBuildingAt(int x, int y) const {
    for (const auto& b : buildings_) {
        if (b && b->getX() == x && b->getY() == y) return b.get();
    }
    return nullptr;
}

void Base::addTech(const std::string& techName) {
    researchedTechs_.insert(techName);
}

bool Base::hasTech(const std::string& techName) const {
    return researchedTechs_.find(techName) != researchedTechs_.end();
}
