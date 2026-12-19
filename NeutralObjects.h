// NeutralObjects.h
#pragma once
#include <string>
#include <memory>
#include <ostream>
#include <istream>
#include "Unit.h"
#include "ILogger.h"

class IInteractionStrategy {
public:
    virtual ~IInteractionStrategy() = default;
    virtual void apply(Unit& unit) const = 0;
    virtual std::string getDescription() const = 0;
};

class RangedEmpowerStrategy : public IInteractionStrategy {
public:
    void apply(Unit& unit) const override;
    std::string getDescription() const override { return "+15 к атаке на 3 хода (Стрелок)"; }
};

class MeleeEmpowerStrategy : public IInteractionStrategy {
public:
    void apply(Unit& unit) const override;
    std::string getDescription() const override { return "+10 к броне и +5 к атаке (Боец ближнего боя)"; }
};

class FlyingEmpowerStrategy : public IInteractionStrategy {
public:
    void apply(Unit& unit) const override;
    std::string getDescription() const override { return "+10 к атаке и ускорение x1.3 (Летающий)"; }
};

class NeutralObject {
protected:
    std::unique_ptr<IInteractionStrategy> strategy_;
    bool isConsumed_;
    std::shared_ptr<ILogger> logger_;

public:
    explicit NeutralObject(std::unique_ptr<IInteractionStrategy> strategy = nullptr);
    virtual ~NeutralObject() = default;

    void setLogger(std::shared_ptr<ILogger> logger) { logger_ = std::move(logger); }
    void setStrategy(std::unique_ptr<IInteractionStrategy> strategy);
    bool isConsumed() const { return isConsumed_; }

    virtual std::string getName() const = 0;
    virtual char getSymbol() const = 0;
    virtual void interact(Unit& unit) = 0;

    friend std::ostream& operator<<(std::ostream& os, const NeutralObject& obj);
    static std::unique_ptr<NeutralObject> parse(std::istream& is);
};

Unit& operator+=(Unit& unit, NeutralObject& obj);

class TreasureChest : public NeutralObject {
private:
    int goldAmount_;
public:
    explicit TreasureChest(int gold = 50);
    std::string getName() const override { return "Сундук"; }
    char getSymbol() const override { return 'C'; }
    void collect(Unit& unit);
    void interact(Unit& unit) override { collect(unit); }
};

class Trap : public NeutralObject {
private:
    int damage_;
public:
    explicit Trap(int damage = 25);
    std::string getName() const override { return "Ловушка"; }
    char getSymbol() const override { return 'T'; }
    void trigger(Unit& unit);
    void interact(Unit& unit) override { trigger(unit); }
};

class Altar : public NeutralObject {
public:
    Altar() = default;
    std::string getName() const override { return "Алтарь"; }
    char getSymbol() const override { return 'A'; }
    void empower(Unit& unit);
    void interact(Unit& unit) override { empower(unit); }
};

class EnergySource : public NeutralObject {
private:
    int healAmount_;
public:
    explicit EnergySource(int heal = 40);
    std::string getName() const override { return "Источник"; }
    char getSymbol() const override { return 'E'; }
    void heal(Unit& unit);
    void interact(Unit& unit) override { heal(unit); }
};
