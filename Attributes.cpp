#include "Attributes.h"
#include <algorithm>

Health::Health(int value) : value_(std::max(0, value)) {}
void Health::decrease(int amount) { value_ -= amount; if (value_ < 0) value_ = 0; }
void Health::increase(int amount) { value_ += amount; }
bool Health::isZero() const { return value_ == 0; }
int Health::getValue() const { return value_; }

Armor::Armor(int value) : value_(std::max(0, value)) {}
int Armor::reduceDamage(int damage) const {
    int finalDamage = damage - value_;
    return finalDamage < 0 ? 0 : finalDamage;
}
int Armor::getValue() const { return value_; }

Attack::Attack(int value) : value_(std::max(0, value)) {}
void Attack::increase(int amount) {
    if (amount > 0) {
        value_ += amount;
    }
}
int Attack::calculateDamage(const Armor& targetArmor) const {
    return targetArmor.reduceDamage(value_);
}
int Attack::getValue() const { return value_; }