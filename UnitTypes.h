#pragma once
#include "Unit.h"

class RangedUnit : public Unit {
public:
    using Unit::Unit;
};

class MeleeUnit : public Unit {
public:
    using Unit::Unit;
};

class FlyingUnit : public Unit {
public:
    using Unit::Unit;
};