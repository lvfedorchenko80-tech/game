// NeutralObjects.cpp
#include "NeutralObjects.h"
#include <iostream>
#include <stdexcept>

void RangedEmpowerStrategy::apply(Unit& unit) const {
    unit.applyTemporaryAttackBuff(15, 3);
}

void MeleeEmpowerStrategy::apply(Unit& unit) const {
    unit.buffArmor(10);
    unit.buffAttack(5);
}

void FlyingEmpowerStrategy::apply(Unit& unit) const {
    unit.buffAttack(10);
    unit.setSpeedMultiplier(1.3);
}

NeutralObject::NeutralObject(std::unique_ptr<IInteractionStrategy> strategy)
    : strategy_(std::move(strategy)), isConsumed_(false), logger_(nullptr) {
}

void NeutralObject::setStrategy(std::unique_ptr<IInteractionStrategy> strategy) {
    strategy_ = std::move(strategy);
}

Unit& operator+=(Unit& unit, NeutralObject& obj) {
    obj.interact(unit);
    return unit;
}

std::ostream& operator<<(std::ostream& os, const NeutralObject& obj) {
    os << obj.getName() << " " << (obj.isConsumed_ ? 1 : 0);
    return os;
}

std::unique_ptr<NeutralObject> NeutralObject::parse(std::istream& is) {
    std::string name;
    int consumed = 0;
    if (!(is >> name >> consumed)) {
        throw std::runtime_error("Invalid NeutralObject stream format");
    }
    std::unique_ptr<NeutralObject> obj;
    if (name == "Сундук" || name == "TreasureChest") obj = std::make_unique<TreasureChest>();
    else if (name == "Ловушка" || name == "Trap") obj = std::make_unique<Trap>();
    else if (name == "Алтарь" || name == "Altar") obj = std::make_unique<Altar>();
    else if (name == "Источник" || name == "EnergySource") obj = std::make_unique<EnergySource>();
    else throw std::runtime_error("Unknown NeutralObject: " + name);

    obj->isConsumed_ = (consumed != 0);
    return obj;
}

TreasureChest::TreasureChest(int gold) : goldAmount_(gold) {}
void TreasureChest::collect(Unit& unit) {
    if (isConsumed_) {
        std::cout << "[Сундук] Уже пуст.\n";
        return;
    }
    unit.addResources(goldAmount_);
    isConsumed_ = true;
    std::cout << "[Сундук] " << unit.getType() << " (ID=" << unit.getId()
        << ") собрал +" << goldAmount_ << " ресурсов.\n";
    if (logger_) {
        logger_->log(LogEvent("INFO", "ENV",
            "Unit " + unit.getType() + " (ID=" + std::to_string(unit.getId())
            + ") collected +" + std::to_string(goldAmount_) + " resources from TreasureChest"));
    }
}

Trap::Trap(int damage) : damage_(damage) {}
void Trap::trigger(Unit& unit) {
    if (isConsumed_) {
        std::cout << "[Ловушка] Уже обезврежена.\n";
        return;
    }
    isConsumed_ = true;
    std::cout << "[Ловушка] Сработала на " << unit.getType() << " (ID=" << unit.getId() << ")!\n";
    if (logger_) {
        logger_->log(LogEvent("WARNING", "ENV",
            "Trap triggered on " + unit.getType() + " (ID=" + std::to_string(unit.getId()) + ")"));
    }
    unit.takeDamage(damage_, 0);
}

void Altar::empower(Unit& unit) {
    if (isConsumed_) {
        std::cout << "[Алтарь] Энергия алтаря иссякла.\n";
        return;
    }
    if (unit.getCategory() == "Ranged") {
        setStrategy(std::make_unique<RangedEmpowerStrategy>());
    }
    else if (unit.getCategory() == "Melee") {
        setStrategy(std::make_unique<MeleeEmpowerStrategy>());
    }
    else {
        setStrategy(std::make_unique<FlyingEmpowerStrategy>());
    }

    if (strategy_) {
        strategy_->apply(unit);
        isConsumed_ = true;
        std::cout << "[Алтарь] Усилил " << unit.getType() << " (ID=" << unit.getId()
            << "): " << strategy_->getDescription() << "\n";
        if (logger_) {
            logger_->log(LogEvent("INFO", "ENV",
                "Altar empowered " + unit.getType() + " (ID=" + std::to_string(unit.getId()) + ")"));
        }
    }
}

EnergySource::EnergySource(int heal) : healAmount_(heal) {}
void EnergySource::heal(Unit& unit) {
    if (isConsumed_) {
        std::cout << "[Источник] Источник истощён.\n";
        return;
    }
    unit.heal(healAmount_);
    isConsumed_ = true;
    std::cout << "[Источник] Восстановил здоровье " << unit.getType()
        << " (ID=" << unit.getId() << ") до " << unit.getHealth().getValue() << " HP.\n";
    if (logger_) {
        logger_->log(LogEvent("INFO", "ENV",
            "EnergySource healed " + unit.getType() + " (ID=" + std::to_string(unit.getId()) + ")"));
    }
}
