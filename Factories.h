#pragma once
#include "Unit.h"
#include "Units.h"


class UnitFactory {
public:
    virtual ~UnitFactory() = default;
    virtual Unit* createUnit(int x, int y) const = 0;
};


class ArcherFactory : public UnitFactory {
public:
    Unit* createUnit(int x, int y) const override;
};

class CrossbowmanFactory : public UnitFactory {
public:
    Unit* createUnit(int x, int y) const override;
};


class SwordsmanFactory : public UnitFactory {
public:
    Unit* createUnit(int x, int y) const override;
};

class SpearmanFactory : public UnitFactory {
public:
    Unit* createUnit(int x, int y) const override;
};


class GriffinFactory : public UnitFactory {
public:
    Unit* createUnit(int x, int y) const override;
};

class PhoenixFactory : public UnitFactory {
public:
    Unit* createUnit(int x, int y) const override;
};