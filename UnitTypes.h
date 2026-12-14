#pragma once
#include "Unit.h"

class RangedUnit : public Unit {
public:
    using Unit::Unit;
    std::string getCategory() const override { return "Ranged"; }
};

class MeleeUnit : public Unit {
public:
    using Unit::Unit;
    std::string getCategory() const override { return "Melee"; }
};

class FlyingUnit : public Unit {
public:
    using Unit::Unit;
    std::string getCategory() const override { return "Flying"; }
};
