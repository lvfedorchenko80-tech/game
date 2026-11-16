#include "Units.h"

Archer::Archer(int x, int y) : RangedUnit(x, y, 80, 5, 30) {}
std::string Archer::getType() const { return "Лучник"; }
Unit* Archer::clone() const { return new Archer(*this); }

Crossbowman::Crossbowman(int x, int y) : RangedUnit(x, y, 90, 10, 40) {}
std::string Crossbowman::getType() const { return "Арбалетчик"; }
Unit* Crossbowman::clone() const { return new Crossbowman(*this); }

Swordsman::Swordsman(int x, int y) : MeleeUnit(x, y, 120, 20, 25) {}
std::string Swordsman::getType() const { return "Мечник"; }
Unit* Swordsman::clone() const { return new Swordsman(*this); }

Spearman::Spearman(int x, int y) : MeleeUnit(x, y, 100, 15, 30) {}
std::string Spearman::getType() const { return "Копейщик"; }
Unit* Spearman::clone() const { return new Spearman(*this); }

Griffin::Griffin(int x, int y) : FlyingUnit(x, y, 110, 15, 35) {}
std::string Griffin::getType() const { return "Грифон"; }
Unit* Griffin::clone() const { return new Griffin(*this); }

Phoenix::Phoenix(int x, int y) : FlyingUnit(x, y, 90, 5, 45) {}
std::string Phoenix::getType() const { return "Феникс"; }
Unit* Phoenix::clone() const { return new Phoenix(*this); }