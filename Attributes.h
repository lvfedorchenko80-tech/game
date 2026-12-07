#pragma once

class Health {
private:
    int value_;
    int maxValue_;
public:
    explicit Health(int value = 100);
    void decrease(int amount);
    void increase(int amount);
    bool isZero() const;
    int getValue() const;
    int getMaxValue() const;
};

class Armor {
private:
    int value_;
public:
    explicit Armor(int value = 0);
    void increase(int amount);
    int reduceDamage(int damage, int bonusArmor = 0) const;
    int getValue() const;
};

class Attack {
private:
    int value_;
public:
    explicit Attack(int value = 10);
    void increase(int amount);
    int calculateDamage(const Armor& targetArmor, int bonusArmor = 0) const;
    int getValue() const;
};
