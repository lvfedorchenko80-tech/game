// Unit.h
#pragma once
#include <string>
#include <memory>
#include <ostream>
#include <istream>
#include "Attributes.h"
#include "Observer.h"
#include "ILogger.h"

class Unit : public IObservable {
private:
    static int nextId_;
protected:
    int id_;
    int x_;
    int y_;
    Health health_;
    Armor armor_;
    Attack attack_;
    int resources_;
    double speedMultiplier_;
    bool destroyedNotified_;
    int buffDuration_;
    int tempAttackBonus_;
    std::shared_ptr<ILogger> logger_;

public:
    Unit(int x, int y, int hp, int arm, int atk);
    Unit(const Unit& other);
    ~Unit() override;

    virtual std::string getType() const = 0;
    virtual std::string getCategory() const = 0;
    virtual Unit* clone() const = 0;

    void setLogger(std::shared_ptr<ILogger> logger);

    void notifyCreated();
    void move(int newX, int newY);
    void buffAttack(int amount);
    void applyTemporaryAttackBuff(int amount, int turns);
    void tickTurn();
    void buffArmor(int amount);
    void heal(int amount);
    void addResources(int amount);
    void setSpeedMultiplier(double mult);

    void takeDamage(int rawDamage, int terrainDefenseBonus = 0);
    void attackTarget(Unit& target, int targetTerrainBonus = 0);

    int getId() const;
    int getX() const;
    int getY() const;
    int getResources() const;
    double getSpeedMultiplier() const;
    int getBuffDuration() const;
    bool isAlive() const;
    const Health& getHealth() const;
    const Armor& getArmor() const;
    const Attack& getAttack() const;

    friend std::ostream& operator<<(std::ostream& os, const Unit& unit);
    static Unit* parse(std::istream& is);
};
