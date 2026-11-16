#include "GameField.h"
#include "Unit.h"
#include "Factories.h"
#include <algorithm>
#include <utility>
#include <iostream>

GameField::GameField(int width, int height, size_t maxUnits)
    : width_(width), height_(height), maxUnits_(maxUnits), grid_(width* height, nullptr) {
}

size_t GameField::index(int x, int y) const {
    return y * width_ + x;
}

size_t GameField::getCurrentUnitCount() const {
    size_t count = 0;
    for (Unit* u : grid_) {
        if (u != nullptr) count++;
    }
    return count;
}

GameField::~GameField() {
    for (Unit* u : grid_) {
        delete u;
    }
}

GameField::GameField(const GameField& other)
    : width_(other.width_), height_(other.height_), maxUnits_(other.maxUnits_), grid_(other.grid_.size(), nullptr) {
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
    : width_(other.width_), height_(other.height_), maxUnits_(other.maxUnits_), grid_(std::move(other.grid_)) {
    other.width_ = 0;
    other.height_ = 0;
    other.maxUnits_ = 0;
    other.grid_.clear();
}

GameField& GameField::operator=(GameField&& other) noexcept {
    if (this != &other) {
        for (Unit* u : grid_) delete u;

        width_ = other.width_;
        height_ = other.height_;
        maxUnits_ = other.maxUnits_;
        grid_ = std::move(other.grid_);

        other.width_ = 0;
        other.height_ = 0;
        other.maxUnits_ = 0;
        other.grid_.clear();
    }
    return *this;
}

bool GameField::addUnit(Unit* unit, int x, int y) {
    if (unit == nullptr) return false;
    if (x < 0 || x >= width_ || y < 0 || y >= height_) return false;
    if (grid_[index(x, y)] != nullptr) return false;
    if (getCurrentUnitCount() >= maxUnits_) return false;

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

    grid_[index(x, y)] = unit;
    return true;
}

Unit* GameField::getUnit(int x, int y) const {
    if (x < 0 || x >= width_ || y < 0 || y >= height_) return nullptr;
    return grid_[index(x, y)];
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
    if (unit == nullptr) {
        return false;
    }

    if (newX < 0 || newX >= width_ || newY < 0 || newY >= height_) {
        return false;
    }

    if (getUnit(newX, newY) != nullptr) {
        return false;
    }

    grid_[index(oldX, oldY)] = nullptr;
    unit->move(newX, newY);
    grid_[index(newX, newY)] = unit;

    return true;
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
    for (int x = 0; x < width_ + 2; ++x) {
        std::cout << "X ";
    }
    std::cout << "\n";

    for (int y = 0; y < height_; ++y) {
        std::cout << "X ";
        for (int x = 0; x < width_; ++x) {
            Unit* u = getUnit(x, y);
            if (u == nullptr) {
                std::cout << ". ";
            }
            else {
                if (u->getType() == "Лучник") std::cout << "Л ";
                else if (u->getType() == "Арбалетчик") std::cout << "А ";
                else if (u->getType() == "Мечник") std::cout << "М ";
                else if (u->getType() == "Копейщик") std::cout << "К ";
                else if (u->getType() == "Грифон") std::cout << "Г ";
                else if (u->getType() == "Феникс") std::cout << "Ф ";
                else std::cout << "? ";
            }
        }
        std::cout << "X\n";
    }

    for (int x = 0; x < width_ + 2; ++x) {
        std::cout << "X ";
    }
    std::cout << "\n";
}