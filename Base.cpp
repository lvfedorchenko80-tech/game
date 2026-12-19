// Base.cpp
#include "Base.h"
#include "GameField.h"
#include <iostream>
#include <stdexcept>

Base::Base(int x, int y, int hp, int defense, int startResources, size_t maxUnits)
    : x_(x), y_(y), health_(hp), defenseLevel_(defense),
    resources_(startResources), maxUnits_(maxUnits), logger_(nullptr) {
}

Base::~Base() {
    clearUnits();
}

void Base::setLogger(std::shared_ptr<ILogger> logger) {
    logger_ = std::move(logger);
    for (Unit* u : ownedUnits_) {
        if (u) u->setLogger(logger_);
    }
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
        if (logger_) logger_->log(LogEvent("WARNING", "BASE", "Failed to create unit: unit limit reached"));
        return nullptr;
    }
    if (spawnX == x_ && spawnY == y_) {
        std::cout << "[База] Отказ: нельзя создать юнита поверх самой базы.\n";
        if (logger_) logger_->log(LogEvent("WARNING", "BASE", "Failed to create unit: spawn cell overlaps base"));
        return nullptr;
    }

    Unit* unit = factory.createUnit(spawnX, spawnY);
    if (!unit) return nullptr;

    if (!field.addUnit(unit, spawnX, spawnY)) {
        delete unit;
        std::cout << "[База] Отказ: клетка (" << spawnX << "," << spawnY << ") недоступна.\n";
        if (logger_) logger_->log(LogEvent("WARNING", "BASE", "Failed to create unit: invalid or occupied cell"));
        return nullptr;
    }

    unit->subscribe(this);
    if (logger_) {
        unit->setLogger(logger_);
        logger_->log(LogEvent("INFO", "BASE",
            "Created unit " + unit->getType() + " (ID=" + std::to_string(unit->getId())
            + ") at (" + std::to_string(spawnX) + "," + std::to_string(spawnY) + ")"));
    }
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
    if (logger_) {
        logger_->log(LogEvent("INFO", "BASE",
            "Spent " + std::to_string(amount) + " resources, remaining " + std::to_string(resources_)));
    }
    return true;
}

void Base::addResources(int amount) {
    if (amount > 0) {
        resources_ += amount;
        if (logger_) {
            logger_->log(LogEvent("INFO", "BASE",
                "Added " + std::to_string(amount) + " resources, total " + std::to_string(resources_)));
        }
    }
}

Building* Base::addBuilding(std::unique_ptr<Building> building) {
    if (!building) return nullptr;
    Building* ptr = building.get();
    if (logger_) {
        logger_->log(LogEvent("INFO", "BASE",
            "Constructed building '" + ptr->getType() + "' (ID=" + std::to_string(ptr->getId())
            + ") at (" + std::to_string(ptr->getX()) + "," + std::to_string(ptr->getY()) + ")"));
    }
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
    if (logger_) {
        logger_->log(LogEvent("INFO", "BASE", "Researched technology '" + techName + "'"));
    }
}

bool Base::hasTech(const std::string& techName) const {
    return researchedTechs_.find(techName) != researchedTechs_.end();
}

std::ostream& operator<<(std::ostream& os, const Base& base) {
    os << base.x_ << " " << base.y_ << " " << base.health_.getValue() << " "
        << base.defenseLevel_.getValue() << " " << base.resources_ << " " << base.maxUnits_;
    return os;
}

std::unique_ptr<Base> Base::parse(std::istream& is) {
    int x = 0, y = 0, hp = 0, def = 0, res = 0;
    size_t maxU = 0;
    if (!(is >> x >> y >> hp >> def >> res >> maxU) || hp <= 0) {
        throw std::runtime_error("Invalid Base stream format");
    }
    return std::make_unique<Base>(x, y, hp, def, res, maxU);
}
