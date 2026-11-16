#pragma once

class Unit;

class GameFieldIterator {
    Unit** ptr;
    Unit** end;
    void skipEmpty();

public:
    GameFieldIterator(Unit** p, Unit** e);

    Unit* operator*() const;
    GameFieldIterator& operator++();
    bool operator!=(const GameFieldIterator& other) const;
};