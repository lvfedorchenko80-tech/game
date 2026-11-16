#pragma once
#include "UnitTypes.h"


class Archer : public RangedUnit {
public:
    Archer(int x, int y);
    std::string getType() const override;
    Unit* clone() const override;
};

class Crossbowman : public RangedUnit {
public:
    Crossbowman(int x, int y);
    std::string getType() const override;
    Unit* clone() const override;
};


class Swordsman : public MeleeUnit {
public:
    Swordsman(int x, int y);
    std::string getType() const override;
    Unit* clone() const override;
};

class Spearman : public MeleeUnit {
public:
    Spearman(int x, int y);
    std::string getType() const override;
    Unit* clone() const override;
};

class Griffin : public FlyingUnit {
public:
    Griffin(int x, int y);
    std::string getType() const override;
    Unit* clone() const override;
};

class Phoenix : public FlyingUnit {
public:
    Phoenix(int x, int y);
    std::string getType() const override;
    Unit* clone() const override;
};