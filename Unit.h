#pragma once
#include <string>
#include "Attributes.h"

class Unit {
protected:
    int x_;
    int y_;
    Health health_;
    Armor armor_;
    Attack attack_;

public:
    Unit(int x, int y, int hp, int arm, int atk);
    virtual ~Unit() = default;

    virtual std::string getType() const = 0;
    virtual Unit* clone() const = 0;

    void move(int newX, int newY);
    void buffAttack(int amount);

    int getX() const;
    int getY() const;
    const Health& getHealth() const;
    const Armor& getArmor() const;
    const Attack& getAttack() const;
};