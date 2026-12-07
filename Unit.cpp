#include "Unit.h"
#include <ctime>
#include <algorithm>

int Unit::nextId_ = 1;

Unit::Unit(int x, int y, int hp, int arm, int atk)
    : id_(nextId_++), x_(x), y_(y), health_(hp), armor_(arm), attack_(atk),
    resources_(0), speedMultiplier_(1.0), destroyedNotified_(false),
    buffDuration_(0), tempAttackBonus_(0) {
}

Unit::Unit(const Unit& other)
    : IObservable(),
    id_(other.id_), x_(other.x_), y_(other.y_),
    health_(other.health_), armor_(other.armor_), attack_(other.attack_),
    resources_(other.resources_), speedMultiplier_(other.speedMultiplier_),
    destroyedNotified_(other.destroyedNotified_),
    buffDuration_(other.buffDuration_), tempAttackBonus_(other.tempAttackBonus_) {
}

Unit::~Unit() {
    if (!destroyedNotified_) {
        destroyedNotified_ = true;
        notify({ UnitEventType::Destroyed, id_, 0, std::time(nullptr) });
    }
    clearObservers();
}

void Unit::notifyCreated() {
    notify({ UnitEventType::Created, id_, 0, std::time(nullptr) });
}

void Unit::move(int newX, int newY) {
    x_ = newX;
    y_ = newY;
}

void Unit::buffAttack(int amount) { attack_.increase(amount); }

void Unit::applyTemporaryAttackBuff(int amount, int turns) {
    if (amount > 0 && turns > 0) {
        attack_.increase(amount);
        tempAttackBonus_ += amount;
        buffDuration_ = turns;
    }
}

void Unit::tickTurn() {
    if (buffDuration_ > 0) {
        --buffDuration_;
        if (buffDuration_ == 0 && tempAttackBonus_ > 0) {
            attack_ = Attack(std::max(0, attack_.getValue() - tempAttackBonus_));
            tempAttackBonus_ = 0;
        }
    }
}

void Unit::buffArmor(int amount) { armor_.increase(amount); }
void Unit::heal(int amount) { health_.increase(amount); }
void Unit::addResources(int amount) { if (amount > 0) resources_ += amount; }
void Unit::setSpeedMultiplier(double mult) { if (mult > 0.0) speedMultiplier_ = mult; }

void Unit::takeDamage(int rawDamage, int terrainDefenseBonus) {
    if (health_.isZero()) return;

    int finalDamage = armor_.reduceDamage(rawDamage, terrainDefenseBonus);
    health_.decrease(finalDamage);
    notify({ UnitEventType::Damaged, id_, finalDamage, std::time(nullptr) });

    if (health_.isZero() && !destroyedNotified_) {
        destroyedNotified_ = true;
        notify({ UnitEventType::Destroyed, id_, finalDamage, std::time(nullptr) });
    }
}

void Unit::attackTarget(Unit& target, int targetTerrainBonus) {
    if (!isAlive() || !target.isAlive()) return;
    target.takeDamage(attack_.getValue(), targetTerrainBonus);
}

int Unit::getId() const { return id_; }
int Unit::getX() const { return x_; }
int Unit::getY() const { return y_; }
int Unit::getResources() const { return resources_; }
double Unit::getSpeedMultiplier() const { return speedMultiplier_; }
int Unit::getBuffDuration() const { return buffDuration_; }
bool Unit::isAlive() const { return !health_.isZero(); }
const Health& Unit::getHealth() const { return health_; }
const Armor& Unit::getArmor() const { return armor_; }
const Attack& Unit::getAttack() const { return attack_; }
