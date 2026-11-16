#pragma once
#include <vector>
#include <cstddef>
#include "GameFieldIterator.h"

class Unit;
class UnitFactory;

class GameField {
private:
    int width_;
    int height_;
    size_t maxUnits_;
    std::vector<Unit*> grid_;

    size_t index(int x, int y) const;
    size_t getCurrentUnitCount() const;

public:
    GameField(int width, int height, size_t maxUnits);

    ~GameField();
    GameField(const GameField& other);
    GameField& operator=(const GameField& other);
    GameField(GameField&& other) noexcept;
    GameField& operator=(GameField&& other) noexcept;

    bool addUnit(Unit* unit, int x, int y);
    bool spawnUnit(const UnitFactory& factory, int x, int y);
    Unit* getUnit(int x, int y) const;
    void removeUnit(int x, int y);
    bool moveUnit(int oldX, int oldY, int newX, int newY);

    
    size_t size() const { return getCurrentUnitCount(); }
    bool empty() const { return getCurrentUnitCount() == 0; }
    void clear();

    
    void print() const;

    GameFieldIterator begin();
    GameFieldIterator end();

    GameFieldIterator begin() const;
    GameFieldIterator end() const;
};