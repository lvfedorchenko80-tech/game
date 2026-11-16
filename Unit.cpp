#include "Unit.h"

Unit::Unit(int x, int y, int hp, int arm, int atk)
    : x_(x), y_(y), health_(hp), armor_(arm), attack_(atk) {
}

void Unit::move(int newX, int newY) {
    x_ = newX;
    y_ = newY;
}

void Unit::buffAttack(int amount) {
    attack_.increase(amount);
}

int Unit::getX() const { return x_; }
int Unit::getY() const { return y_; }
const Health& Unit::getHealth() const { return health_; }
const Armor& Unit::getArmor() const { return armor_; }
const Attack& Unit::getAttack() const { return attack_; }