#include "Attributes.h"
#include <algorithm>

Health::Health(int value) : value_(std::max(0, value)), maxValue_(std::max(0, value)) {}
void Health::decrease(int amount) {
    if (amount > 0) {
        value_ = std::max(0, value_ - amount);
    }
}
void Health::increase(int amount) {
    if (amount > 0) {
        value_ = std::min(maxValue_, value_ + amount);
    }
}
bool Health::isZero() const { return value_ == 0; }
int Health::getValue() const { return value_; }
int Health::getMaxValue() const { return maxValue_; }

Armor::Armor(int value) : value_(std::max(0, value)) {}
void Armor::increase(int amount) {
    if (amount > 0) value_ += amount;
}
int Armor::reduceDamage(int damage, int bonusArmor) const {
    int effectiveArmor = value_ + std::max(0, bonusArmor);
    int finalDamage = damage - effectiveArmor;
    return finalDamage < 0 ? 0 : finalDamage;
}
int Armor::getValue() const { return value_; }

Attack::Attack(int value) : value_(std::max(0, value)) {}
void Attack::increase(int amount) {
    if (amount > 0) value_ += amount;
}
int Attack::calculateDamage(const Armor& targetArmor, int bonusArmor) const {
    return targetArmor.reduceDamage(value_, bonusArmor);
}
int Attack::getValue() const { return value_; }
