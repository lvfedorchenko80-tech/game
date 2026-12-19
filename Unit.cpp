// Unit.cpp
#include "Unit.h"
#include "Units.h"
#include <ctime>
#include <algorithm>
#include <stdexcept>

int Unit::nextId_ = 1;

Unit::Unit(int x, int y, int hp, int arm, int atk)
    : id_(nextId_++), x_(x), y_(y), health_(hp), armor_(arm), attack_(atk),
    resources_(0), speedMultiplier_(1.0), destroyedNotified_(false),
    buffDuration_(0), tempAttackBonus_(0), logger_(nullptr) {
}

Unit::Unit(const Unit& other)
    : IObservable(),
    id_(other.id_), x_(other.x_), y_(other.y_),
    health_(other.health_), armor_(other.armor_), attack_(other.attack_),
    resources_(other.resources_), speedMultiplier_(other.speedMultiplier_),
    destroyedNotified_(other.destroyedNotified_),
    buffDuration_(other.buffDuration_), tempAttackBonus_(other.tempAttackBonus_),
    logger_(other.logger_) {
}

Unit::~Unit() {
    if (!destroyedNotified_) {
        destroyedNotified_ = true;
        notify({ UnitEventType::Destroyed, id_, 0, std::time(nullptr) });
    }
    clearObservers();
}

void Unit::setLogger(std::shared_ptr<ILogger> logger) {
    logger_ = std::move(logger);
}

void Unit::notifyCreated() {
    notify({ UnitEventType::Created, id_, 0, std::time(nullptr) });
}

void Unit::move(int newX, int newY) {
    x_ = newX;
    y_ = newY;
    if (logger_) {
        logger_->log(LogEvent("INFO", "UNIT:" + getType(),
            getType() + " (ID=" + std::to_string(id_) + ") moved to ("
            + std::to_string(x_) + "," + std::to_string(y_) + ")"));
    }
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

void Unit::heal(int amount) {
    int before = health_.getValue();
    health_.increase(amount);
    int healed = health_.getValue() - before;
    if (logger_ && healed > 0) {
        logger_->log(LogEvent("INFO", "UNIT:" + getType(),
            getType() + " (ID=" + std::to_string(id_) + ") healed +" + std::to_string(healed)
            + " HP (" + std::to_string(health_.getValue()) + "/" + std::to_string(health_.getMaxValue()) + ")"));
    }
}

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
        if (logger_) {
            logger_->log(LogEvent("ALERT", "COMBAT",
                "Unit " + getType() + " (ID=" + std::to_string(id_) + ") destroyed!"));
        }
    }
}

void Unit::attackTarget(Unit& target, int targetTerrainBonus) {
    if (!isAlive() || !target.isAlive()) return;
    if (logger_) {
        logger_->log(LogEvent("INFO", "UNIT:" + getType(),
            getType() + " (ID=" + std::to_string(id_) + ") attacks "
            + target.getType() + " (ID=" + std::to_string(target.getId()) + ")"));
    }
    int beforeHp = target.getHealth().getValue();
    target.takeDamage(attack_.getValue(), targetTerrainBonus);
    int dealt = beforeHp - target.getHealth().getValue();
    if (logger_) {
        logger_->log(LogEvent("INFO", "COMBAT",
            "Damage " + std::to_string(dealt) + ", " + target.getType() + " health "
            + std::to_string(target.getHealth().getValue()) + "/" + std::to_string(target.getHealth().getMaxValue())));
    }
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

std::ostream& operator<<(std::ostream& os, const Unit& unit) {
    os << unit.getType() << " " << unit.id_ << " " << unit.x_ << " " << unit.y_ << " "
        << unit.health_.getValue() << " " << unit.armor_.getValue() << " "
        << unit.attack_.getValue() << " " << unit.resources_;
    return os;
}

Unit* Unit::parse(std::istream& is) {
    std::string type;
    int id = 0, x = 0, y = 0, hp = 0, arm = 0, atk = 0, res = 0;
    if (!(is >> type >> id >> x >> y >> hp >> arm >> atk >> res) || hp < 0 || arm < 0 || atk < 0) {
        throw std::runtime_error("Invalid Unit stream format");
    }
    Unit* u = nullptr;
    if (type == "Лучник" || type == "Archer") u = new Archer(x, y);
    else if (type == "Арбалетчик" || type == "Crossbowman") u = new Crossbowman(x, y);
    else if (type == "Мечник" || type == "Swordsman") u = new Swordsman(x, y);
    else if (type == "Копейщик" || type == "Spearman") u = new Spearman(x, y);
    else if (type == "Грифон" || type == "Griffin") u = new Griffin(x, y);
    else if (type == "Феникс" || type == "Phoenix") u = new Phoenix(x, y);
    else throw std::runtime_error("Unknown Unit type: " + type);

    u->id_ = id;
    u->health_ = Health(hp);
    u->armor_ = Armor(arm);
    u->attack_ = Attack(atk);
    u->resources_ = res;
    return u;
}
