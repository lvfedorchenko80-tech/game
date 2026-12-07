#include "NeutralObjects.h"
#include <iostream>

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
    : strategy_(std::move(strategy)), isConsumed_(false) {
}

void NeutralObject::setStrategy(std::unique_ptr<IInteractionStrategy> strategy) {
    strategy_ = std::move(strategy);
}

Unit& operator+=(Unit& unit, NeutralObject& obj) {
    obj.interact(unit);
    return unit;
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
}

Trap::Trap(int damage) : damage_(damage) {}
void Trap::trigger(Unit& unit) {
    if (isConsumed_) {
        std::cout << "[Ловушка] Уже обезврежена.\n";
        return;
    }
    isConsumed_ = true;
    std::cout << "[Ловушка] Сработала на " << unit.getType() << " (ID=" << unit.getId() << ")!\n";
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
}
