#include "Factories.h"

Unit* ArcherFactory::createUnit(int x, int y) const { return new Archer(x, y); }
Unit* CrossbowmanFactory::createUnit(int x, int y) const { return new Crossbowman(x, y); }

Unit* SwordsmanFactory::createUnit(int x, int y) const { return new Swordsman(x, y); }
Unit* SpearmanFactory::createUnit(int x, int y) const { return new Spearman(x, y); }

Unit* GriffinFactory::createUnit(int x, int y) const { return new Griffin(x, y); }
Unit* PhoenixFactory::createUnit(int x, int y) const { return new Phoenix(x, y); }