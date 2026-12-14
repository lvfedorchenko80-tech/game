#pragma once
#include <vector>
#include <memory>
#include <cstddef>
#include "GameFieldIterator.h"
#include "TerrainMap.h"
#include "Base.h"

class Unit;
class UnitFactory;

class GameField {
private:
    int width_;
    int height_;
    size_t maxUnits_;
    std::vector<Unit*> grid_;
    TerrainMap map_;
    Base* base_;

    size_t index(int x, int y) const;
    size_t getCurrentUnitCount() const;

public:
    GameField(int width, int height, size_t maxUnits);

    ~GameField();
    GameField(const GameField& other);
    GameField& operator=(const GameField& other);
    GameField(GameField&& other) noexcept;
    GameField& operator=(GameField&& other) noexcept;

    void setBase(Base* base);
    Base* getBase() const { return base_; }
    int getWidth() const { return width_; }
    int getHeight() const { return height_; }
    TerrainMap& getMap() { return map_; }
    const TerrainMap& getMap() const { return map_; }

    bool isCellFreeForBuilding(int x, int y) const;

    bool addUnit(Unit* unit, int x, int y);
    bool spawnUnit(const UnitFactory& factory, int x, int y);
    Unit* getUnit(int x, int y) const;
    Unit* getUnitById(int id) const;
    void removeUnit(int x, int y);
    bool moveUnit(int oldX, int oldY, int newX, int newY);
    bool combat(int attackerX, int attackerY, int targetX, int targetY);
    void nextTurn();

    size_t size() const { return getCurrentUnitCount(); }
    bool empty() const { return getCurrentUnitCount() == 0; }
    void clear();

    void print() const;

    GameFieldIterator begin();
    GameFieldIterator end();
    GameFieldIterator begin() const;
    GameFieldIterator end() const;
};
