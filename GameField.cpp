#include "GameField.h"
#include "Unit.h"
#include "Factories.h"
#include <algorithm>
#include <utility>
#include <iostream>

GameField::GameField(int width, int height, size_t maxUnits)
    : width_(width), height_(height), maxUnits_(maxUnits),
    grid_(width* height, nullptr), map_(width, height), base_(nullptr) {
}

size_t GameField::index(int x, int y) const {
    return static_cast<size_t>(y) * width_ + x;
}

size_t GameField::getCurrentUnitCount() const {
    size_t count = 0;
    for (Unit* u : grid_) {
        if (u != nullptr) count++;
    }
    return count;
}

GameField::~GameField() {
    for (Unit* u : grid_) delete u;
}

GameField::GameField(const GameField& other)
    : width_(other.width_), height_(other.height_), maxUnits_(other.maxUnits_),
    grid_(other.grid_.size(), nullptr), map_(other.width_, other.height_), base_(nullptr) {
    for (size_t i = 0; i < other.grid_.size(); ++i) {
        if (other.grid_[i] != nullptr) {
            grid_[i] = other.grid_[i]->clone();
        }
    }
}

GameField& GameField::operator=(const GameField& other) {
    if (this != &other) {
        for (Unit* u : grid_) delete u;
        width_ = other.width_;
        height_ = other.height_;
        maxUnits_ = other.maxUnits_;
        map_ = TerrainMap(other.width_, other.height_);
        base_ = nullptr;
        grid_.assign(other.grid_.size(), nullptr);

        for (size_t i = 0; i < other.grid_.size(); ++i) {
            if (other.grid_[i] != nullptr) {
                grid_[i] = other.grid_[i]->clone();
            }
        }
    }
    return *this;
}

GameField::GameField(GameField&& other) noexcept
    : width_(other.width_), height_(other.height_), maxUnits_(other.maxUnits_),
    grid_(std::move(other.grid_)), map_(std::move(other.map_)), base_(other.base_) {
    other.width_ = 0;
    other.height_ = 0;
    other.maxUnits_ = 0;
    other.base_ = nullptr;
    other.grid_.clear();
}

GameField& GameField::operator=(GameField&& other) noexcept {
    if (this != &other) {
        for (Unit* u : grid_) delete u;
        width_ = other.width_;
        height_ = other.height_;
        maxUnits_ = other.maxUnits_;
        grid_ = std::move(other.grid_);
        map_ = std::move(other.map_);
        base_ = other.base_;

        other.width_ = 0;
        other.height_ = 0;
        other.maxUnits_ = 0;
        other.base_ = nullptr;
        other.grid_.clear();
    }
    return *this;
}

void GameField::setBase(Base* base) { base_ = base; }

bool GameField::isCellFreeForBuilding(int x, int y) const {
    if (x < 0 || x >= width_ || y < 0 || y >= height_) return false;
    if (base_ && base_->getX() == x && base_->getY() == y) return false;
    if (base_ && base_->hasBuildingAt(x, y)) return false;
    if (grid_[index(x, y)] != nullptr) return false;
    const TerrainProxy* proxy = map_.getTerrainAt(x, y);
    if (proxy && proxy->getName() == "Горы") return false;
    return true;
}

bool GameField::addUnit(Unit* unit, int x, int y) {
    if (unit == nullptr) return false;
    if (x < 0 || x >= width_ || y < 0 || y >= height_) return false;
    if (base_ && base_->getX() == x && base_->getY() == y) return false;
    if (base_ && base_->hasBuildingAt(x, y)) return false;
    if (grid_[index(x, y)] != nullptr) return false;
    if (getCurrentUnitCount() >= maxUnits_) return false;

    const TerrainProxy* proxy = map_.getTerrainAt(x, y);
    if (proxy && !proxy->canPass(*unit)) return false;

    unit->move(x, y);
    grid_[index(x, y)] = unit;
    return true;
}

bool GameField::spawnUnit(const UnitFactory& factory, int x, int y) {
    if (x < 0 || x >= width_ || y < 0 || y >= height_) return false;
    if (grid_[index(x, y)] != nullptr) return false;
    if (getCurrentUnitCount() >= maxUnits_) return false;

    Unit* unit = factory.createUnit(x, y);
    if (!unit) return false;

    if (!addUnit(unit, x, y)) {
        delete unit;
        return false;
    }
    return true;
}

Unit* GameField::getUnit(int x, int y) const {
    if (x < 0 || x >= width_ || y < 0 || y >= height_) return nullptr;
    return grid_[index(x, y)];
}

Unit* GameField::getUnitById(int id) const {
    for (Unit* u : *this) {
        if (u && u->getId() == id) return u;
    }
    return nullptr;
}

void GameField::removeUnit(int x, int y) {
    if (x < 0 || x >= width_ || y < 0 || y >= height_) return;
    delete grid_[index(x, y)];
    grid_[index(x, y)] = nullptr;
}

void GameField::clear() {
    for (Unit*& u : grid_) {
        delete u;
        u = nullptr;
    }
}

bool GameField::moveUnit(int oldX, int oldY, int newX, int newY) {
    Unit* unit = getUnit(oldX, oldY);
    if (unit == nullptr) return false;
    if (newX < 0 || newX >= width_ || newY < 0 || newY >= height_) return false;
    if (base_ && base_->getX() == newX && base_->getY() == newY) return false;
    if (base_ && base_->hasBuildingAt(newX, newY)) return false;
    if (getUnit(newX, newY) != nullptr) return false;

    const TerrainProxy* proxy = map_.getTerrainAt(newX, newY);
    if (proxy && !proxy->canPass(*unit)) return false;

    grid_[index(oldX, oldY)] = nullptr;
    unit->move(newX, newY);
    grid_[index(newX, newY)] = unit;

    if (proxy) {
        unit->setSpeedMultiplier(proxy->getSpeedMultiplier(*unit));
    }

    NeutralObject* obj = map_.getNeutralObjectAt(newX, newY);
    if (obj && !obj->isConsumed()) {
        *unit += *obj;
        if (!unit->isAlive()) {
            removeUnit(newX, newY);
        }
    }
    return true;
}

bool GameField::combat(int attackerX, int attackerY, int targetX, int targetY) {
    Unit* attacker = getUnit(attackerX, attackerY);
    Unit* target = getUnit(targetX, targetY);
    if (!attacker || !target || attacker == target) return false;

    const TerrainProxy* targetTerrain = map_.getTerrainAt(targetX, targetY);
    int defenseBonus = targetTerrain ? targetTerrain->getDefenseBonus(*target) : 0;

    std::cout << "[Бой] " << attacker->getType() << " атакует " << target->getType()
        << " (бонус защиты ландшафта: +" << defenseBonus << ")\n";

    attacker->attackTarget(*target, defenseBonus);
    if (!target->isAlive()) removeUnit(targetX, targetY);
    return true;
}

void GameField::nextTurn() {
    for (Unit* u : *this) {
        u->tickTurn();
    }
}

GameFieldIterator GameField::begin() {
    return GameFieldIterator(grid_.data(), grid_.data() + grid_.size());
}
GameFieldIterator GameField::end() {
    return GameFieldIterator(grid_.data() + grid_.size(), grid_.data() + grid_.size());
}
GameFieldIterator GameField::begin() const {
    return GameFieldIterator(const_cast<Unit**>(grid_.data()), const_cast<Unit**>(grid_.data()) + grid_.size());
}
GameFieldIterator GameField::end() const {
    return GameFieldIterator(const_cast<Unit**>(grid_.data()) + grid_.size(), const_cast<Unit**>(grid_.data()) + grid_.size());
}

void GameField::print() const {
    for (int x = 0; x < width_ + 2; ++x) std::cout << "X ";
    std::cout << "\n";

    for (int y = 0; y < height_; ++y) {
        std::cout << "X ";
        for (int x = 0; x < width_; ++x) {
            if (base_ && base_->getX() == x && base_->getY() == y) {
                std::cout << "B ";
                continue;
            }
            if (base_) {
                Building* b = base_->getBuildingAt(x, y);
                if (b != nullptr) {
                    std::cout << b->getSymbol() << " ";
                    continue;
                }
            }
            Unit* u = getUnit(x, y);
            if (u != nullptr) {
                if (u->getType() == "Лучник") std::cout << "Л ";
                else if (u->getType() == "Арбалетчик") std::cout << "А ";
                else if (u->getType() == "Мечник") std::cout << "М ";
                else if (u->getType() == "Копейщик") std::cout << "К ";
                else if (u->getType() == "Грифон") std::cout << "Г ";
                else if (u->getType() == "Феникс") std::cout << "Ф ";
                else std::cout << "? ";
                continue;
            }
            NeutralObject* obj = map_.getNeutralObjectAt(x, y);
            if (obj && !obj->isConsumed()) {
                std::cout << obj->getSymbol() << " ";
                continue;
            }
            const TerrainProxy* t = map_.getTerrainAt(x, y);
            std::cout << (t ? t->getSymbol() : '.') << " ";
        }
        std::cout << "X\n";
    }

    for (int x = 0; x < width_ + 2; ++x) std::cout << "X ";
    std::cout << "\n";
}
