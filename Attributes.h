#pragma once

class Health {
private:
    int value_;
public:
    explicit Health(int value = 100);
    void decrease(int amount);
    void increase(int amount);
    bool isZero() const;
    int getValue() const;
};

class Armor {
private:
    int value_;
public:
    explicit Armor(int value = 0);
    int reduceDamage(int damage) const;
    int getValue() const;
};

class Attack {
private:
    int value_;
public:
    explicit Attack(int value = 10);
    void increase(int amount);
    int calculateDamage(const Armor& targetArmor) const;
    int getValue() const;
};